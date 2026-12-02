import argparse, ctypes, struct, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cc  # noqa: E402
import colsim  # noqa: E402
import pcdump as P  # noqa: E402

k32 = P.k32
FUNC, VREGS = 0x63a8ac, 0x63a36c
ENTRY = 0x58c320
MERGED, REDUNDANT, INPLACE = 0x58c84f, 0x58c897, 0x58c123
PAIR = {0x58c3a4: "back", 0x58c3b8: "back-ldm", 0x58c94c: "fwd", 0x58c960: "fwd-ldm"}
FWDSP = {0x58c94c: 0x24 + 0xc, 0x58c960: 0x24 + 8}
OFFS = (0x58c446, 0x58c4ac)
MISS = {
    0x58b490: ((0x18, 0x1c), "same base: the load that writes the base must be the higher address"),
    0x58b5d8: ((0x18, 0x1c), "same base: the load that writes the base must be the higher address"),
    0x58b545: ((0x18, 0x1c), "misaligned offset"),
    0x58b56c: ((0x18, 0x1c), "register order: lower address needs the lower register"),
    0x58b274: ((0x10, 0x14), "indexed+add: register order (indexed load needs the lower register)"),
    0x58b2a7: ((0x10, 0x14), "indexed+add: indexed load is not before the [rE,#imm] load"),
    0x58b377: ((0x10, 0x14), "indexed+add: base/index redefined between the add and the indexed load"),
}
C100 = {0x58c113: "store between the two (0x58be00)", 0x58c13f: "earlier insn cannot move (0x58be60)",
        0x58c158: "later insn cannot move (0x58be60)"}
BE60 = {
    0x58be7b: "store between", 0x58bef4: "X dst used between", 0x58c002: "X dst redefined between",
    0x58c01c: "X base redefined between", 0x58bf18: "X src redefined between", 0x58c072: "X base redefined between",
    0x58bf42: "X base redefined between", 0x58c09c: "X list reg used between", 0x58c0ab: "X list reg redefined between",
    0x58c0cb: "X list reg redefined between", 0x58c0f2: "X base redefined between",
}
DSTBASE = 0x58c03f
RL_FOUND, RL_DSTREDEF, RL_MOV = 0x58c860, 0x58c871, 0x58c8a1
RL_IN, RL_OUT, RL_BASE, RL_STORE = 0x58d1a7, 0x58d1ac, 0x58cd8e, 0x58cda3
DELETE, PEEP2_IN, PEEP2_OUT, ASSIGN_DEL = 0x4f89c0, 0x471d42, 0x471d47, 0x513d9b
AFTER_P1 = 0x471cd4
DEL_WHERE = {0x513d9b: "assign 0x513cf0: copy whose webs got the same colour",
             0x50b222: "colouring-loop coalesce: copy merged", 0x50b238: "colouring-loop coalesce: copy already one web"}
HANDLERS = [0x585fb0, 0x586030, 0x5860f0, 0x5861b0, 0x586200, 0x586320, 0x586540, 0x586920, 0x586cb0, 0x586d40,
            0x586e60, 0x586f70, 0x587250, 0x587370, 0x5874b0, 0x587520, 0x587910, 0x587cb0, 0x587ee0, 0x588300,
            0x5884a0, 0x588680, 0x588930, 0x588ad0, 0x588b40, 0x588fe0, 0x589290, 0x5893c0, 0x5893f0, 0x589410,
            0x589530, 0x589610, 0x589620, 0x589630, 0x589910, 0x589c80, 0x589c90, 0x58a920, 0x58aa90, 0x58aab0,
            0x58acb0, 0x58b620, 0x58ba30, 0x58ba50, 0x58ba70, 0x58bb10, 0x58c320, 0x58ca60, 0x58d2c0, 0x58d400,
            0x58d550, 0x58d6b0, 0x58d780, 0x58dbd0, 0x58dce0, 0x58dd30, 0x58ddd0, 0x58deb0, 0x58e060, 0x58e150]
BPS = [ENTRY, *OFFS, MERGED, REDUNDANT, INPLACE, DSTBASE, RL_FOUND, RL_DSTREDEF, RL_MOV, RL_IN, RL_OUT, RL_BASE,
       RL_STORE] + list(PAIR) + list(MISS) + list(C100) + list(BE60)
DEL_BPS = [DELETE, PEEP2_IN, PEEP2_OUT, AFTER_P1]


def handler_of(ret):
    return max((h for h in HANDLERS if h <= ret), default=0)


def run(cmdline, cwd, env, want, out, near=False, deletes=False):
    si = P.SI(); si.cb = ctypes.sizeof(P.SI); pi = P.PI()
    envb = "".join("%s=%s\0" % kv for kv in env.items()) + "\0"
    if not k32.CreateProcessW(None, ctypes.create_unicode_buffer(cmdline), None, None, False,
                              2 | 0x400, ctypes.create_unicode_buffer(envb), str(cwd), ctypes.byref(si), ctypes.byref(pi)):
        raise ctypes.WinError(ctypes.get_last_error())
    hp = pi.hProcess

    def rd(a, n):
        b = ctypes.create_string_buffer(n)
        if not a or not k32.ReadProcessMemory(hp, a, b, n, None):
            return b"\0" * n
        return b.raw

    def u32(a):
        return struct.unpack("<I", rd(a, 4))[0]

    def wr(a, b):
        k32.WriteProcessMemory(hp, a, b, len(b), None); k32.FlushInstructionCache(hp, a, len(b))

    def fname():
        fo = u32(FUNC)
        hn = u32(fo + 8) if fo else 0
        return rd(hn + 0xa, 256).split(b"\0")[0].decode("latin1") if hn else "?"

    def text(p):
        if not p:
            return "-"
        raw = rd(p, 0x2e)
        fl = struct.unpack_from("<I", raw, 0xc)[0]
        op, cond, form, nops = struct.unpack_from("<hBBh", raw, 0x28)
        o = rd(p + 0x2e, 0xe * max(nops, 0))
        ops = []
        for i in range(max(min(nops, 16), 0)):
            kind, ocls, f = struct.unpack_from("<BbH", o, i * 0xe)
            v = struct.unpack_from("<h", o, i * 0xe + 4)[0] if kind in (0, 1) else struct.unpack_from("<i", o, i * 0xe + 2)[0]
            ops.append([kind, ocls, f, v])
        return "%-28s f%-2d fl%x" % (colsim.fmt({"op": op, "cond": cond, "ops": ops}), form, fl)

    orig = {}
    st = {"cur": None, "step": None, "rl": False, "mov": False, "peep2": False, "post": False}
    bps = BPS + (DEL_BPS if deletes else [])

    def flush():
        c = st["cur"]
        if c and (c["ev"] or near) and (want is None or c["fn"] == want):
            out("%s  visit %s" % (c["fn"], c["I"]))
            for e in c["ev"]:
                out("    " + e)
        st["cur"] = None

    ev = P.DE(); ctx = ctypes.create_string_buffer(716)
    code = None
    while True:
        if not k32.WaitForDebugEvent(ctypes.byref(ev), 0xFFFFFFFF):
            break
        cont = 0x00010002
        if ev.code == 3:
            for bp in bps:
                orig[bp] = rd(bp, 1); wr(bp, b"\xcc")
        elif ev.code == 1:
            exc = struct.unpack_from("<I", bytes(ev.u), 0)[0]
            addr = struct.unpack_from("<Q", bytes(ev.u), 16)[0]
            if exc in (0x80000003, 0x4000001f) and addr in orig:
                ht = k32.OpenThread(0x1FFFFF, False, ev.tid)
                struct.pack_into("<I", ctx, 0, 0x10007)
                k32.Wow64GetThreadContext(ht, ctx)
                G = lambda off: struct.unpack_from("<I", ctx, off)[0]
                eax, ebx, ebp, esp = G(0xb0), G(0xa4), G(0xb4), G(0xc4)
                c = st["cur"]
                if addr == AFTER_P1:
                    st["post"] = True
                elif addr == PEEP2_IN:
                    flush(); st["peep2"] = True
                elif addr == PEEP2_OUT:
                    st["peep2"] = st["post"] = False
                elif addr == DELETE:
                    ret = u32(esp)
                    if st["post"] and (want is None or fname() == want):
                        where = ("peephole %x" % handler_of(ret) if st["peep2"]
                                 else DEL_WHERE.get(ret, "colouring, other caller"))
                        msg = "DELETE %s  (%s, ret %x)" % (text(u32(esp + 4)).split("  ")[0], where, ret)
                        if c is not None and st["peep2"]:
                            c["ev"].append(msg)
                        else:
                            out("%s  %s" % (fname(), msg))
                elif addr == RL_IN:
                    st["rl"] = True
                elif addr == RL_OUT:
                    st["rl"] = False
                elif addr == ENTRY:
                    flush()
                    if u32(VREGS) == 0:
                        st["cur"] = {"fn": fname(), "I": text(u32(esp + 4)), "Ip": u32(esp + 4), "ev": []}
                elif c is None:
                    pass
                elif addr in PAIR:
                    other = ebp if addr not in FWDSP else u32(esp + FWDSP[addr])
                    if eax:
                        c["ev"].append("pair(%s) with %s  lower=%s" % (PAIR[addr], text(other), text(eax).split("  ")[0]))
                        lo, hi = (other, c["Ip"]) if addr not in FWDSP else (c["Ip"], other)
                        q, n = u32(lo), 0
                        while q and q != hi and n < 64:
                            c["ev"].append("  | between: " + text(q)); q = u32(q); n += 1
                elif addr in OFFS:
                    if eax != 4:
                        c["ev"].append("REJECT: lower access must be at #0 or #4 (ldmia/ldmib), or indexed with the other at #4")
                elif addr in MISS and near:
                    (oa, ob), why = MISS[addr]
                    c["ev"].append("near-miss: %s  [%s | %s]" % (why, text(u32(esp + oa)).split("  ")[0], text(u32(esp + ob)).split("  ")[0]))
                elif addr in C100:
                    if (addr == 0x58c113) == bool(eax):
                        c["ev"].append("REJECT: " + C100[addr])
                elif addr in BE60:
                    if eax:
                        c["ev"].append("  fail: %s  (X=%s)" % (BE60[addr], text(u32(esp + 0x20)).split("  ")[0]))
                elif addr == DSTBASE:
                    c["ev"].append("  fail: earlier load writes its own base register (X=%s)" % text(u32(esp + 0x20)).split("  ")[0])
                elif addr == INPLACE:
                    c["ev"].append("in-place add (add rB,rB,...): move checks skipped")
                elif addr == MERGED:
                    c["ev"].append("MERGED -> %s" % text(ebx))
                elif addr == RL_FOUND:
                    st["mov"] = False
                    c["ev"].append("redundant-load candidate: %s (same opcode/form/address, base not redefined, no store between)"
                                   % text(ebp).split("  ")[0])
                elif addr == RL_DSTREDEF:
                    if eax:
                        c["ev"].append("  redundant-load: earlier load's dst redefined between -> keep scanning")
                elif addr == RL_MOV:
                    st["mov"] = True
                elif addr in (RL_BASE, RL_STORE) and st["rl"] and near:
                    if eax:
                        c["ev"].append("  redundant-load near-miss: %s" % (
                            "base/index redefined between" if addr == RL_BASE else "store between"))
                elif addr == REDUNDANT:
                    c["ev"].append("REDUNDANT LOAD %s" % ("-> mov I.dst,P.dst inserted, load deleted" if st["mov"]
                                                          else "deleted (same dst)"))
                wr(addr, orig[addr])
                struct.pack_into("<I", ctx, 0xb8, addr)
                struct.pack_into("<I", ctx, 0xc0, G(0xc0) | 0x100)
                st["step"] = addr
                k32.Wow64SetThreadContext(ht, ctx)
                k32.CloseHandle(ht)
            elif exc in (0x80000004, 0x4000001e) and st["step"] is not None:
                wr(st["step"], b"\xcc")
                st["step"] = None
            elif exc not in (0x80000003, 0x4000001f):
                cont = 0x80010001
        elif ev.code == 5:
            code = struct.unpack_from("<I", bytes(ev.u), 0)[0]
            k32.ContinueDebugEvent(ev.pid, ev.tid, cont)
            break
        k32.ContinueDebugEvent(ev.pid, ev.tid, cont)
    flush()
    k32.CloseHandle(pi.hThread); k32.CloseHandle(hp)
    return code


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("tu"); ap.add_argument("--src"); ap.add_argument("--func"); ap.add_argument("--out"); ap.add_argument("--near", action="store_true")
    ap.add_argument("--deletes", action="store_true")
    a = ap.parse_args()
    obj = cc.ROOT / "build/schedsim/obj/ldmtrace" / (Path(a.src or a.tu).stem + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    f = open(a.out, "w") if a.out else sys.stdout
    code = run(subprocess.list2cmdline(cc.command(a.tu, "stock", obj, a.src)), cc.ROOT, cc.ENV, a.func,
               lambda s: f.write(s + "\n"), a.near, a.deletes)
    if code != 0:
        print("COMPILE FAILED (exit %s)" % code, file=sys.stderr)
    sys.exit(0 if code == 0 else 1)
