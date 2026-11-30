import argparse
import struct
import sys


def varint(d, p):
    b = d[p]
    p += 1
    v = b & 0x3f
    for k in range(b >> 6):
        v |= d[p] << (6 + 6 * k)
        p += 1
    return v, p


def decode(d, p=0):
    total, p = varint(d, p)
    recs, p = varint(d, p)
    out = bytearray()
    for _ in range(recs + 1):
        p += 2
        ctrl = 0
        while True:
            ctrl >>= 2
            if not ctrl & 0x100:
                ctrl = d[p] | 0xff00
                p += 1
            op = ctrl & 3
            if op == 0:
                break
            if op == 1:
                out.append(d[p])
                p += 1
            elif op == 2:
                b0, b1 = d[p], d[p + 1]
                p += 2
                s = len(out) - (b0 | ((b1 & 0xf0) << 4))
                for k in range((b1 & 0x0f) + 2):
                    out.append(out[s + k])
            else:
                n, v = d[p] + 2, d[p + 1]
                p += 2
                out.extend([v] * n)
    if len(out) != total:
        raise ValueError(f"decoded 0x{len(out):x} bytes, header says 0x{total:x}")
    return bytes(out), p


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file")
    ap.add_argument("offset", type=lambda s: int(s, 0))
    ap.add_argument("-o", "--out")
    a = ap.parse_args()
    data = open(a.file, "rb").read()
    out, end = decode(data, a.offset)
    print(f"0x{a.offset:x}: 0x{end - a.offset:x} packed -> 0x{len(out):x}", file=sys.stderr)
    if a.out:
        open(a.out, "wb").write(out)


if __name__ == "__main__":
    main()
