import argparse, copy, json, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import colsim as C  # noqa: E402


def live_out(rec, blk):
    bits = bytes.fromhex(blk["liveout"])
    return {i for i in range(rec["N"]) if i // 8 < len(bits) and bits[i // 8] >> (i % 8) & 1}


def provenance(rec, a, b):
    cls, g = rec["cls"], rec["globals"]
    hits, ranges = [], {a: [], b: []}
    for blk in rec["blocks"]:
        live = live_out(rec, blk)
        il = blk["insns"]
        for k in range(len(il) - 1, -1, -1):
            ins = il[k]
            ops = ins["ops"]
            ro = C.regops(ins, cls)
            src1 = ops[1][3] if len(ops) > 1 and ops[1][0] == 0 else None
            for v in (a, b):
                if v in live:
                    ranges[v].append((blk["id"], k))
            for o in ro:
                if o[2] & 2:
                    for r in live:
                        if ins["flags"] & 0x10 and r == src1:
                            continue
                        if {o[3], r} == {a, b}:
                            hits.append((blk["id"], k, ins, "def %s while %s live below" % (C.rname(o[3]), C.rname(r))))
            for o in ro:
                if o[2] & 2 and not o[2] & 1:
                    live.discard(o[3])
            for o in ro:
                if o[2] & 1:
                    live.add(o[3])
            for x, y in C.special_edges(ins, il[k + 1] if k + 1 < len(il) else None, g):
                if {x, y} == {a, b}:
                    hits.append((blk["id"], k, ins, "opcode constraint (special_edges)"))
            if ins["flags"] & 8:
                for o in ro:
                    if o[2] & 8 and {o[3]} | set(g["callregs"]) >= {a, b} and o[3] in (a, b):
                        hits.append((blk["id"], k, ins, "call-clobber operand"))
    if a < rec["start"] and b < rec["start"]:
        hits.append((None, None, None, "physical clique"))
    return hits, ranges


def occurrences(rec, v):
    out = []
    for blk in rec["blocks"]:
        for k, ins in enumerate(blk["insns"]):
            for o in C.regops(ins, rec["cls"]):
                if o[3] == v:
                    out.append((blk["id"], k, "def" if o[2] & 2 else "use", ins))
                    break
    return out


def reorder(rec, bid, spec):
    rec = copy.deepcopy(rec)
    blk = next(b for b in rec["blocks"] if b["id"] == bid)
    il = blk["insns"]
    n = len(il)
    if "," in spec or spec.isdigit():
        order = [int(x) for x in spec.split(",")]
        order += [k for k in range(n) if k not in order]
    else:
        order = list(range(n))
        for mv in spec.split(";"):
            k, how, j = mv.split(":")
            k, j = int(k), int(j)
            order.remove(k)
            order.insert(order.index(j) + (1 if how == "after" else 0), k)
    blk["insns"] = [il[k] for k in order]
    return rec, order


def rebuild(rec):
    E = C.build_edges(rec)
    adj = {n["i"]: set() for n in rec["nodes"]}
    for x, y in E:
        if rec["nodes"][x]["flags"] & 4 or rec["nodes"][y]["flags"] & 4:
            continue
        adj[x].add(y); adj[y].add(x)
    flags = {n["i"]: n["flags"] for n in rec["nodes"]}
    for n in rec["nodes"]:
        n["adj"] = sorted(adj[n["i"]])
        n["deg"] = C.degree(n["i"], adj, flags)
        for k in ("cost", "R", "D", "M", "cflags"):
            n.pop(k, None)
    rec["costs"] = False
    return rec


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dump")
    ap.add_argument("--func", required=True)
    ap.add_argument("--fn", type=int)
    ap.add_argument("--round", type=int)
    ap.add_argument("--edge", nargs=2, metavar=("A", "B"))
    ap.add_argument("--block", type=int)
    ap.add_argument("--order")
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args()
    recs = [json.loads(l) for l in open(a.dump)]
    sel = [r for r in recs if r.get("kind") == "round" and r["func"] == a.func and (a.fn is None or r["fn"] == a.fn)]
    if not sel:
        sys.exit("no rounds for %s" % a.func)
    rec = sel[-1] if a.round is None else next(r for r in sel if r["round"] == a.round)
    s = rec["start"]
    if a.order:
        if a.block is None:
            sys.exit("--order needs --block")
        new, order = reorder(rec, a.block, a.order)
        new = rebuild(new)
        base = C.run(rebuild(copy.deepcopy(rec)))
        t = C.run(new)
        print("block b%d new order: %s" % (a.block, ",".join(map(str, order))))
        if a.show:
            blk = next(b for b in new["blocks"] if b["id"] == a.block)
            for k, ins in enumerate(blk["insns"]):
                print("   %2d (was %2d)  %s" % (k, order[k], C.fmt(ins, s)))
        old_e, new_e = C.build_edges(rec), C.build_edges(new)
        print("edges  -" + " ".join("%s,%s" % (C.rname(x, s), C.rname(y, s)) for x, y in sorted(old_e - new_e)))
        print("edges  +" + " ".join("%s,%s" % (C.rname(x, s), C.rname(y, s)) for x, y in sorted(new_e - old_e)))
        ch = [v for v in sorted(set(base["colour"]) | set(t["colour"])) if base["colour"].get(v) != t["colour"].get(v)]
        for v in ch:
            print("  %-6s %-10s %s -> %s" % (C.rname(v, s), rec["nodes"][v]["var"] or "", C.rname(base["colour"].get(v, -1)),
                                            C.rname(t["colour"].get(v, -1)) if t["colour"].get(v, -1) >= 0 else "SPILL"))
        if not ch:
            print("  no web changes register")
        if not t["ok"]:
            print("round fails: spill " + " ".join(C.rname(v, s) for v in t["failed"]))
        rec = new
    if a.edge:
        x, y = C.parse_reg(a.edge[0]), C.parse_reg(a.edge[1])
        hits, ranges = provenance(rec, x, y)
        print("edge %s,%s: %s" % (C.rname(x, s), C.rname(y, s), "PRESENT" if hits else "absent"))
        for bid, k, ins, why in hits:
            print("   b%s:%s  %-40s %s" % (bid, k, C.fmt(ins, s) if ins else "", why))
        if not hits:
            for v in (x, y):
                if v < s:
                    print("   %s: physical; occurrences:" % C.rname(v, s))
                else:
                    print("   %s (%s): occurrences:" % (C.rname(v, s), rec["nodes"][v]["var"] or "temp"))
                for bid, k, kind, ins in occurrences(rec, v):
                    print("      b%d:%-3d %-3s %s" % (bid, k, kind, C.fmt(ins, s)))
            print("   an edge needs a def of one while the other is live below it (not a copy of it),")
            print("   i.e. one of the defs above inside the other's range [first def .. last use].")


if __name__ == "__main__":
    main()
