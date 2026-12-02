#!/usr/bin/env python3
"""Find real names for retail functions using the July 17 prototype's .gnu.linkonce sections.

The July 17 prototype (disc_july17/SLUS_207.72) has no symbol table, but its section headers survived:
every inline function that was emitted out of line got its own `.gnu.linkonce.t.<mangled name>` section,
and every vtable a `.gnu.linkonce.d._vt$<class>` section. This script fingerprints each named prototype
function (with addresses masked out: jal/j targets, lui immediates, $gp offsets and %lo offsets that use a
lui'd register) and looks for the same fingerprint at an 8-byte-aligned address in the retail .text.

    python3 scripts/proto_linkonce.py                 report matches (default: docs/proto_linkonce_matches.txt)
    python3 scripts/proto_linkonce.py --vtables Cls    dump prototype vtables whose class name contains Cls
    python3 scripts/proto_linkonce.py --proto disc_SSX3PS2Demo/SSX3.ELF --out docs/proto_linkonce_demo.txt
                                                       the same for another prototype (the PS2 demo has 285
                                                       linkonce names July 17 lacks)

A match is "unique" when exactly one retail address has the fingerprint and every prototype function with
that fingerprint has the same name. Short functions (a getter is 2-3 instructions) match many places, so
they're reported as ambiguous. Always confirm a match by reading the code before renaming.
"""
import os, re, struct, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROTO = os.path.join(ROOT, "disc_july17", "SLUS_207.72")
# --proto PATH: another prototype with linkonce section names (e.g. disc_SSX3PS2Demo/SSX3.ELF); --out PATH
if "--proto" in sys.argv:
    PROTO = os.path.abspath(sys.argv[sys.argv.index("--proto") + 1])
RETAIL = os.path.join(ROOT, "disc", "SLUS_207.72")
SYMS = os.path.join(ROOT, "config", "symbol_addrs.txt")
OUT = os.path.join(ROOT, "docs", "proto_linkonce_matches.txt")
if "--out" in sys.argv:
    OUT = os.path.abspath(sys.argv[sys.argv.index("--out") + 1])
MIN_WORDS = 4  # shorter functions are too generic to place
RCMP_START = 0x0042E000  # retail address of the RCMP library code (linkonce order not reversed there)


def sections(data):
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    raw = [struct.unpack_from("<IIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    stroff = raw[shstrndx][4]
    out = []
    for name, typ, flags, addr, foff, size in raw:
        end = data.index(b"\0", stroff + name)
        out.append((data[stroff + name:end].decode("latin1"), addr, foff, size))
    return out


def load_segments(data):
    """Program headers -> list of (vaddr, offset, filesz) for reading the retail ELF by address."""
    phoff, = struct.unpack_from("<I", data, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", data, 0x2A)
    segs = []
    for i in range(phnum):
        typ, off, vaddr, paddr, filesz, memsz, flags, align = struct.unpack_from("<8I", data, phoff + i * phentsize)
        if typ == 1 and filesz:
            segs.append((vaddr, off, filesz, flags))
    return segs


IMM_OPS = {0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1E, 0x1F,
           0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x31, 0x35, 0x37, 0x39,
           0x3D, 0x3F}


def fingerprint(words):
    out = []
    lui_regs = {}
    for i, w in enumerate(words):
        op = w >> 26
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        if op in (2, 3):                       # j / jal
            w &= 0xFC000000
        elif op == 0x0F:                       # lui
            lui_regs[rt] = i
            w &= 0xFFFF0000
        elif op in IMM_OPS and (rs == 28 or (rs in lui_regs and i - lui_regs[rs] <= 8)):
            w &= 0xFFFF0000                    # $gp-relative, or %lo() of a lui'd address
        out.append(w)
    return tuple(out)


def read_words(data, foff, size):
    return list(struct.unpack_from(f"<{size // 4}I", data, foff))


def read_at(data, segs, addr):
    for vaddr, off, filesz, flags in segs:
        if vaddr <= addr < vaddr + filesz:
            return struct.unpack_from("<I", data, off + addr - vaddr)[0]
    return None


_SEGS = {}


def starts_function(data, addr):
    """True if the previous function ends just before addr: `jr ra` + delay slot, then nop padding."""
    segs = _SEGS.setdefault(id(data), load_segments(data))
    a = addr - 4
    for _ in range(2):                         # up to two padding nops
        if read_at(data, segs, a) == 0 and read_at(data, segs, a - 4) != 0x03E00008:
            a -= 4
    return read_at(data, segs, a - 4) == 0x03E00008


def load_names():
    names = {}
    for line in open(SYMS, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            names[int(m.group(2), 16)] = m.group(1)
    return names


def dump_vtables(want):
    data = open(PROTO, "rb").read()
    secs = sections(data)
    by_addr = {a: n[len(".gnu.linkonce.t."):] for n, a, f, s in secs if n.startswith(".gnu.linkonce.t.")}
    for n, a, f, s in secs:
        if n.startswith(".gnu.linkonce.d._vt$") and any(w in n for w in want):
            print(f"{n[len('.gnu.linkonce.d.'):]}  (prototype {a:08x}, {s // 8} slots)")
            for k in range(0, s, 8):
                delta, idx, fn = struct.unpack_from("<hhI", data, f + k)
                print(f"   +{k:#04x}  fn {fn:08x}  {by_addr.get(fn, '')}")


def main():
    if "--vtables" in sys.argv:
        dump_vtables(sys.argv[sys.argv.index("--vtables") + 1:])
        return
    proto = open(PROTO, "rb").read()
    retail = open(RETAIL, "rb").read()

    # prototype fingerprints -> names
    by_fp = defaultdict(set)
    proto_addr = {}
    for n, a, f, s in sections(proto):
        if n.startswith(".gnu.linkonce.t."):
            proto_addr[n[len(".gnu.linkonce.t."):]] = a
    for n, a, f, s in sections(proto):
        if n.startswith(".gnu.linkonce.t.") and s >= MIN_WORDS * 4:
            words = read_words(proto, f, s)
            while words and words[-1] == 0:   # trailing alignment nops
                words.pop()
            if len(words) >= MIN_WORDS:
                by_fp[fingerprint(words)].add(n[len(".gnu.linkonce.t."):])

    # index retail executable segments: first MIN_WORDS fingerprinted words at each 8-byte boundary
    lengths = sorted({len(fp) for fp in by_fp})
    wanted = {fp[:MIN_WORDS] for fp in by_fp}
    hits = defaultdict(list)
    for vaddr, off, filesz, flags in load_segments(retail):
        if not flags & 1:
            continue
        words = read_words(retail, off, filesz - filesz % 4)
        for i in range(0, len(words) - MIN_WORDS, 2):
            head = fingerprint(words[i:i + MIN_WORDS])
            if head in wanted:
                hits[head].append((vaddr + i * 4, words, i))

    names = load_names()
    unique, ordered, ambiguous, agree, disagree = [], [], [], 0, []
    for fp, pnames in by_fp.items():
        found = []
        for addr, words, i in hits.get(fp[:MIN_WORDS], []):
            if fingerprint(words[i:i + len(fp)]) == fp:
                found.append(addr)
        if not found:
            continue
        label = " / ".join(sorted(pnames))
        if len(found) == 1 and len(pnames) == 1:
            addr = found[0]
            cur = names.get(addr, "")
            pname = next(iter(pnames))
            if cur == pname:
                agree += 1
            elif cur and not re.match(r"(func|FUN)_[0-9A-Fa-f]{8}", cur):
                disagree.append((addr, cur, pname))
            elif starts_function(retail, addr):
                unique.append((addr, cur or "(no entry)", pname, len(fp)))
            else:
                ambiguous.append((pname + "  [not at a function start]", len(fp), [f"{addr:08X}"], 1))
        elif (1 < len(found) == len(pnames) <= 6 and max(found) - min(found) < 0x400
              and max(proto_addr[p] for p in pnames) - min(proto_addr[p] for p in pnames) < 0x400
              and all(starts_function(retail, a) for a in found)):
            # Same code emitted for several nearby functions in both builds: pair them up by position. The
            # prototype lays linkonce sections out in reverse (325 of 350 neighbouring known pairs), so the
            # lowest retail address goes with the highest prototype address. The exceptions are all in the
            # separately built RCMP library at the end of .text, which keeps the same order.
            sign = 1 if min(found) >= RCMP_START else -1
            for addr, pname in zip(sorted(found), sorted(pnames, key=lambda p: sign * proto_addr[p])):
                cur = names.get(addr, "")
                if cur == pname:
                    agree += 1
                elif cur and not re.match(r"(func|FUN)_[0-9A-Fa-f]{8}", cur):
                    disagree.append((addr, cur, pname))
                else:
                    ordered.append((addr, cur or "(no entry)", pname, len(fp)))
        else:
            ambiguous.append((label, len(fp), [f"{a:08X}" for a in found[:8]], len(found)))

    with open(OUT, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("# Retail functions matched to July 17 prototype .gnu.linkonce names (scripts/proto_linkonce.py)\n")
        fh.write(f"# already named the same: {agree}; new unique matches: {len(unique)}; "
                 f"conflicting with an existing name: {len(disagree)}; ambiguous: {len(ambiguous)}\n\n")
        fh.write("## Unique matches (address, current name, prototype name, instructions)\n")
        for addr, cur, pname, n in sorted(unique):
            fh.write(f"0x{addr:08X}  {cur:<40}  {pname}  ({n})\n")
        fh.write("\n## Matched by order (identical code at n nearby places for n names; paired in reverse prototype order)\n")
        for addr, cur, pname, n in sorted(ordered):
            fh.write(f"0x{addr:08X}  {cur:<40}  {pname}  ({n})\n")
        fh.write("\n## Conflicts with an existing name (check by hand)\n")
        for addr, cur, pname in sorted(disagree):
            fh.write(f"0x{addr:08X}  {cur:<40}  {pname}\n")
        fh.write("\n## Ambiguous (fingerprint found at several addresses or shared by several names)\n")
        for label, n, addrs, count in sorted(ambiguous):
            fh.write(f"{label}  ({n} instr)  {count} places: {' '.join(addrs)}{' ...' if count > 8 else ''}\n")
    print(f"agree {agree}, new unique {len(unique)}, conflicts {len(disagree)}, ambiguous {len(ambiguous)} -> {OUT}")
    if "--names-file" in sys.argv:
        path = sys.argv[sys.argv.index("--names-file") + 1]
        with open(path, "w", encoding="utf-8", newline="\n") as fh:
            for addr, cur, pname, n in sorted(unique):
                fh.write(f"0x{addr:08X} {pname}\n")
        print(f"wrote {len(unique)} '<address> <name>' lines to {path} (for rename_symbol.py --file)")


if __name__ == "__main__":
    main()
