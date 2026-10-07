"""Prints the cross-width latency comparison written by `make sweep`."""
import json
import sys

CLK_NS = 3.33
rows = [json.loads(l) for l in open(sys.argv[1] if len(sys.argv) > 1 else "latency.jsonl")]
widths = sorted({r["bus_bits"] for r in rows})
tests = list(dict.fromkeys(r["test"] for r in rows))
by = {(r["bus_bits"], r["test"]): r for r in rows}

def cell(r, key, f="avg"):
    v = r.get(key)
    return "-" if v is None else f"{v[f]:g}"

print("\nAll tests passed:" , all(r["passed"] for r in rows))
for key, label in (("msg last byte     -> decision", "message last byte -> decision"),
                   ("packet first byte -> decision", "packet first byte -> decision")):
    print(f"\n{label}  (cycles @ 300 MHz: avg [min-max])")
    print(f"{'scenario':<34}" + "".join(f"{w:>7}-bit{'':<11}" for w in widths))
    for t in tests:
        line = f"{t:<34}"
        for w in widths:
            r = by.get((w, t))
            line += (f"{cell(r, key):>7} [{cell(r, key, 'min')}-{cell(r, key, 'max')}]".ljust(22)
                     if r else f"{'-':>22}")
        print(line)

print("\nStage breakdown, clean A/B (cycles):")
stages = ["msg last byte -> dedup out", "parser out -> book BBO", "book BBO  -> decision"]
print(f"{'stage':<34}" + "".join(f"{w:>9}-bit" for w in widths))
for s in stages:
    print(f"{s:<34}" + "".join(f"{cell(by[(w, 'clean A/B')], s):>13}" for w in widths))
tot = "msg last byte     -> decision"
print(f"{'TOTAL (cycles)':<34}" + "".join(f"{cell(by[(w, 'clean A/B')], tot):>13}" for w in widths))
print(f"{'TOTAL (ns @ 300 MHz)':<34}" +
      "".join(f"{by[(w, 'clean A/B')][tot]['avg'] * CLK_NS:>13.1f}" for w in widths))
