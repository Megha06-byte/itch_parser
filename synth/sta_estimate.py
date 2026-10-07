"""First-order static timing estimate on a Yosys synth_xilinx JSON netlist.

Bit-level longest path between registers (or module ports, treated as
registered on the other side), with a simple UltraScale+ (-2 speed grade)
delay model:

  clock-to-Q 0.10 ns, setup 0.06 ns, clock uncertainty 0.10 ns
  LUT (any input -> O)            0.10 ns
  routing per net                 0.20 + 0.06*log2(fanout+1) ns (max 0.80)
  carry chain (CARRY4/CARRY8)     S/DI entry 0.15 ns, 0.01 ns per bit after;
                                  CO -> CI between carry cells is dedicated
  MUXF7/8/9                       data 0.06 ns (dedicated from LUT), select 0.20
  DSP48E2 (combinational)         1.60 ns
  INV / BUFG / IBUF               absorbed (no delay)

Routing is the dominant and least predictable term; Vivado results after
placement typically land within about +-25% of this for moderate designs, worse
for high fanout or congested regions. Use it to rank paths, not to sign off.
"""
import json
import math
import sys
from collections import defaultdict

CLK2Q, SETUP, UNCERT = 0.10, 0.06, 0.10
LUT_D, MUX_DATA, MUX_SEL, DSP_D = 0.10, 0.06, 0.20, 1.60
CARRY_ENTRY, CARRY_BIT = 0.15, 0.01


def net_delay(fanout):
    return min(0.80, 0.20 + 0.06 * math.log2(fanout + 1))


def analyse(path, top=None, show=3):
    nl = json.load(open(path))
    mods = nl["modules"]
    top = top or next(n for n, m in mods.items() if m.get("attributes", {}).get("top"))
    m = mods[top]
    cells = m["cells"]

    # bit -> readable name
    name = {}
    for n, d in m["netnames"].items():
        hidden = d.get("hide_name", 0) or n.startswith("$")
        for i, b in enumerate(d["bits"]):
            if isinstance(b, int) and (b not in name or (not hidden and name[b][1])):
                name[b] = (f"{n}[{i}]" if len(d["bits"]) > 1 else n, hidden)

    # aliases: INV / BUFG / IBUF are transparent
    alias = {}
    for c in cells.values():
        t = c["type"]
        if t in ("INV", "BUFG", "IBUF", "BUFGCE"):
            ins = [b for p, bs in c["connections"].items()
                   if c["port_directions"][p] == "input" for b in bs]
            outs = [b for p, bs in c["connections"].items()
                    if c["port_directions"][p] == "output" for b in bs]
            if ins and outs and isinstance(ins[0], int):
                alias[outs[0]] = ins[0]

    def root(b):
        seen = 0
        while b in alias and seen < 64:
            b = alias[b]
            seen += 1
        return b

    # fanout per (root) bit, counting real cell input pins
    fanout = defaultdict(int)
    for c in cells.values():
        if c["type"] in ("INV", "BUFG", "IBUF", "BUFGCE"):
            continue
        for p, bs in c["connections"].items():
            if c["port_directions"].get(p) == "input":
                for b in bs:
                    if isinstance(b, int):
                        fanout[root(b)] += 1

    # graph: edges from source bit to dest bit with weight
    edges = defaultdict(list)       # src -> [(dst, w, celltype)]
    indeg = defaultdict(int)
    sources = {}                    # bit -> arrival
    endpoints = []                  # (bit, kind)
    unknown = set()

    def add(src, dst, w, t):
        src = root(src)
        edges[src].append((dst, w, t))
        indeg[dst] += 1

    for cname, c in cells.items():
        t = c["type"]
        con = c["connections"]
        ins = lambda p: [b for b in con.get(p, []) if isinstance(b, int)]
        if t in ("INV", "BUFG", "IBUF", "BUFGCE"):
            if t == "IBUF":
                for b in con.get("O", []):
                    if isinstance(b, int):
                        sources[b] = CLK2Q
            continue
        if t == "OBUF":
            for b in ins("I"):
                endpoints.append((root(b), "output"))
            continue
        if t.startswith("SRL"):                 # shift register: Q ~0.6 ns after clk
            for b in con.get("Q", []) + con.get("Q31", []):
                if isinstance(b, int):
                    sources[b] = 0.60
            for p in ("D", "CE"):
                for b in ins(p):
                    endpoints.append((root(b), cname))
            continue
        if t.startswith("FD"):
            for b in con["Q"]:
                sources[b] = CLK2Q
            for p in ("D", "CE", "R", "S"):
                for b in ins(p):
                    endpoints.append((root(b), cname))
            continue
        if t.startswith("LUT"):
            o = con["O"][0]
            for p, bs in con.items():
                if p.startswith("I"):
                    for b in bs:
                        if isinstance(b, int):
                            add(b, o, ("net", LUT_D), t)
            continue
        if t in ("MUXF7", "MUXF8", "MUXF9"):
            o = con["O"][0]
            for b in ins("I0") + ins("I1"):
                add(b, o, ("ded", MUX_DATA), t)
            for b in ins("S"):
                add(b, o, ("net", MUX_SEL), t)
            continue
        if t in ("CARRY4", "CARRY8"):
            w = 4 if t == "CARRY4" else 8
            O, CO = con.get("O", []), con.get("CO", [])
            for i in range(w):
                outs = [x for x in (O[i] if i < len(O) else None,
                                    CO[i] if i < len(CO) else None) if isinstance(x, int)]
                for j in range(i + 1):
                    for p in ("S", "DI"):
                        bs = con.get(p, [])
                        if j < len(bs) and isinstance(bs[j], int):
                            for o in outs:
                                add(bs[j], o, ("net", CARRY_ENTRY + CARRY_BIT * (i - j)), t)
                for p in ("CI", "CYINIT", "CI_TOP"):
                    for b in ins(p):
                        for o in outs:
                            add(b, o, ("ded", CARRY_BIT * (i + 1)), t)
            continue
        if t == "DSP48E2":
            outs = [b for p, bs in con.items() if c["port_directions"][p] == "output"
                    for b in bs if isinstance(b, int)]
            for p, bs in con.items():
                if c["port_directions"][p] == "input" and p not in ("CLK",):
                    for b in bs:
                        if isinstance(b, int):
                            for o in outs:
                                add(b, o, ("net", DSP_D), t)
            continue
        unknown.add(t)

    # dedicated-net detection: CI fed by CARRY CO, MUXF data fed by LUT/MUXF
    def weight(src, kind, intrinsic):
        if kind == "ded":
            return intrinsic
        return net_delay(fanout[src]) + intrinsic

    # Kahn topological pass (longest path)
    arr = dict(sources)
    pred = {}
    queue = [b for b in set(list(edges.keys()) + list(sources.keys())) if indeg[b] == 0]
    for b in queue:
        arr.setdefault(b, CLK2Q)
    remaining = dict(indeg)
    qi = 0
    while qi < len(queue):
        s = queue[qi]
        qi += 1
        a = arr.get(s, CLK2Q)
        for d, (kind, intr), t in edges.get(s, []):
            v = a + weight(s, kind, intr)
            if v > arr.get(d, -1):
                arr[d] = v
                pred[d] = (s, t)
            remaining[d] -= 1
            if remaining[d] == 0:
                queue.append(d)
    loops = sum(1 for b, n in remaining.items() if n > 0)

    results = []
    for b, ep in endpoints:
        if b not in arr:
            continue
        total = arr[b] + net_delay(fanout[b]) + SETUP + UNCERT
        results.append((total, b, ep))
    results.sort(reverse=True)

    def trace(b):
        chain = []
        while b in pred:
            s, t = pred[b]
            chain.append(t)
            b = s
        return list(reversed(chain)), b

    out = {"top": top, "unknown": sorted(unknown), "loops": loops, "paths": []}
    seen_ep = set()
    for total, b, ep in results:
        chain, start = trace(b)
        key = name.get(b, (str(b),))[0].split("[")[0]
        if key in seen_ep:
            continue
        seen_ep.add(key)
        luts = sum(1 for t in chain if t.startswith("LUT"))
        carry = sum(1 for t in chain if t.startswith("CARRY"))
        muxf = sum(1 for t in chain if t.startswith("MUXF"))
        dsp = sum(1 for t in chain if t == "DSP48E2")
        out["paths"].append(dict(ns=round(total, 2), fmax=round(1000 / total),
                                 start=name.get(start, (str(start),))[0],
                                 end=name.get(b, (str(b),))[0],
                                 luts=luts, carry=carry, muxf=muxf, dsp=dsp))
        if len(out["paths"]) >= show:
            break
    return out


if __name__ == "__main__":
    for p in sys.argv[1:]:
        r = analyse(p)
        print(f"\n== {p}  (top {r['top']})  unknown cells: {r['unknown']}  unresolved: {r['loops']}")
        for x in r["paths"]:
            print(f"  {x['ns']:5.2f} ns  ~{x['fmax']:4d} MHz  LUT {x['luts']:2d}  CARRY {x['carry']:2d}  "
                  f"MUXF {x['muxf']}  DSP {x['dsp']}  |  {x['start']}  ->  {x['end']}")
