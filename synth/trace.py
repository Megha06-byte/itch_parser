import sys
src = open("sta_estimate.py").read().replace('    return out\n\n\nif __name__', '    out["_pred"]=pred; out["_name"]=name; out["_results"]=results\n    return out\n\n\nif __name__')
ns = {}; exec(compile(src, "sta_mod", "exec"), ns)
r = ns["analyse"](sys.argv[1], show=1)
pred, name, res = r["_pred"], r["_name"], r["_results"]
for rank in range(int(sys.argv[2]) if len(sys.argv) > 2 else 1):
    total, b, ep = res[rank]
    chain = []
    while b in pred:
        s, t = pred[b]; chain.append((t, name.get(b, (str(b),))[0])); b = s
    chain.append(("START", name.get(b, (str(b),))[0]))
    print(f"--- {total:.2f} ns")
    last = None
    for t, n in reversed(chain):
        short = n if not n.startswith("$") else "~"
        if t.startswith("CARRY") and last and last.startswith("CARRY"):
            continue
        print(f"  {t:7s} {short[:70]}")
        last = t
