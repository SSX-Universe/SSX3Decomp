#!/usr/bin/env python3
"""For stack-slot rotations in otherwise identical code: shows the GCSE expression hash table of one function, the
order PRE inserts its temporaries in, and the instruction count that sets the table size.

    scripts/rtl_gcse_hash.py src/intersect/overlaplist.cpp gettyped           # compiles with -dF -dG first
    scripts/rtl_gcse_hash.py src/intersect/overlaplist.cpp gettyped --no-build

Give the bare function name (gettyped, not cOverlapList::gettyped): the .gcse dump labels functions without the
class. The function argument is a regex matched against the ";; Function" headers.

Spill slots go in ascending pseudo number, and PRE numbers its temporaries in hash-bucket order. The hash of a
(plus (reg B) (const_int K)) address is (13258 + B + K) mod S. The bucket count S comes from the function's insn
count n before GCSE: (n/2)|1 or ((n+64)/2)|1 in the cases studied; this script prints n and the real S so you can
check. To reorder the slots without changing the final code, the pre-GCSE insn count (or a base pseudo number) has to
change; see docs/hard_partials_lessons.md section 3.8."""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "rtl_dumps")


def section(path, fn):
    text = open(path, errors="replace").read()
    m = re.search(r"^;; Function [^\n]*(?:%s)[^\n]*\n(.*?)(?=^;; Function |\Z)" % fn, text, re.S | re.M)
    if not m:
        sys.exit("no function matching %r in %s" % (fn, path))
    return m.group(1)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 2:
        sys.exit(__doc__)
    src, fn = args
    if "--no-build" not in sys.argv:
        subprocess.run([os.path.join(ROOT, "scripts", "rtl_dump.sh"), src, "-dF -dG"], check=True,
                       stdout=subprocess.DEVNULL)
    base = os.path.join(OUT, os.path.splitext(os.path.basename(src))[0])
    gcse = section(base + ".cc.gcse", fn)
    addr = section(base + ".cc.addressof", fn)

    n = len(re.findall(r"^\((?:insn|call_insn|jump_insn)[/a-z]* ", addr, re.M))
    m = re.search(r"Expression hash table \((\d+) buckets", gcse)
    S = int(m.group(1)) if m else None
    print("insns before GCSE (addressof dump): n = %d" % n)
    print("hash buckets: S = %s   ((n/2)|1 = %d, ((n+64)/2)|1 = %d)" % (S, (n // 2) | 1, ((n + 64) // 2) | 1))

    exprs = re.findall(r"Index (\d+) \(hash value (\d+)\)\n\s*(\(.*?)(?=\nIndex |\n\n|\Z)", gcse, re.S)
    plus = []
    for idx, h, body in exprs:
        m = re.match(r"\(plus:SI \(reg(?:/\w)*:SI (\d+)\)\s+\(const_int (-?\d+)", body)
        if m:
            plus.append((int(h), m.group(1), int(m.group(2)), idx))
    if plus:
        print("\nreg + const expressions (hash, base pseudo, offset, index), in hash order:")
        seen = set()
        for h, b, k, idx in sorted(plus):
            if (b, k) in seen:
                continue
            seen.add((b, k))
            print("  %4d  r%-5s %+6d  (index %s)" % (h, b, k, idx))

    pre = []
    for e, r in re.findall(r"PRE: redundant insn \d+ \(expression (\d+)\).*?reaching reg is (\d+)", gcse):
        if (e, r) not in pre:
            pre.append((e, r))
    if pre:
        print("\nPRE temporaries in creation order (expression index -> reaching pseudo):")
        for e, r in pre:
            print("  expr %s -> r%s" % (e, r))


if __name__ == "__main__":
    main()
