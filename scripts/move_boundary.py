#!/usr/bin/env python3
"""Moves the boundary between two adjacent units in config/ssx3_us.yaml, and the functions with it.

usage: move_boundary.py <first unit> <second unit> <new boundary address> [--apply]

The second unit then starts at the new address (a retail vram address, e.g. 0x169418). Functions between the
old and the new boundary move from the end of the first unit's .cpp to the start of the second's, or the other
way round, each with the comment lines directly above its INCLUDE_ASM and its #ifdef SKIP_ASM body. The
#include lines of the giving unit that the receiving unit lacks are added after the receiver's last #include.
Data pieces are not touched: if a moved function owns C-defined data, the build fails and says so.
"""
import re
import sys

YAML = "config/ssx3_us.yaml"
VRAM = 0xFF000  # vram minus file offset for the main segment


def blocks(text, unit):
    """Splits a unit's source into (head, [(symbol, block text)], tail). The tail is what follows the last
    function's block from the first top-level INCLUDE_RODATA on: it belongs to the unit, not the function."""
    starts = [m.start() for m in re.finditer(r'^INCLUDE_ASM\("%s",' % re.escape(unit), text, re.M)]
    if not starts:
        return text, [], ""
    tail = ""
    r = re.search(r"^INCLUDE_RODATA\(", text[starts[-1]:], re.M)
    if r:
        tail = text[starts[-1] + r.start():]
        text = text[:starts[-1] + r.start()]
    # a block starts at the comment lines directly above its INCLUDE_ASM
    def back(k):
        while True:
            j = text.rfind("\n", 0, k - 1)
            if text[j + 1:k].startswith("//"):
                k = j + 1
            else:
                return k
    starts = [back(k) for k in starts]
    head = text[:starts[0]]
    out = []
    for i, k in enumerate(starts):
        e = starts[i + 1] if i + 1 < len(starts) else len(text)
        b = text[k:e]
        sym = re.search(r'INCLUDE_ASM\("[^"]+",\s*([^)]+)\)', b).group(1).strip()
        out.append((sym, b.rstrip("\n") + "\n"))
    return head, out, tail


def main():
    a_unit, b_unit, new = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
    apply = "--apply" in sys.argv
    addrs = {}
    for l in open("config/symbol_addrs.txt"):
        m = re.match(r"(\S+) = 0x([0-9A-Fa-f]+);.*type:func", l)
        if m:
            addrs[m.group(1)] = int(m.group(2), 16)
    y = open(YAML).read()
    m = re.search(r"( *- \[0x)([0-9a-f]+)(, cpp, %s\])" % re.escape(b_unit), y)
    old = int(m.group(2), 16) + VRAM
    ma = re.search(r" *- \[0x([0-9a-f]+), cpp, %s\]\n" % re.escape(a_unit), y)
    assert ma and ma.end() == m.start(), "units are not adjacent"
    pa, pb = "src/%s.cpp" % a_unit, "src/%s.cpp" % b_unit
    ta, tb = open(pa).read(), open(pb).read()
    ha, ba, ra = blocks(ta, a_unit)
    hb, bb, rb = blocks(tb, b_unit)
    if new < old:   # tail of A -> head of B
        moving = [x for x in ba if new <= addrs[x[0]] < old]
        assert moving and moving == ba[len(ba) - len(moving):], "moving functions are not A's tail"
        ba = ba[:len(ba) - len(moving)]
        bb = moving + bb
        giver_head, recv = ha, "b"
    else:           # head of B -> tail of A
        moving = [x for x in bb if old <= addrs[x[0]] < new]
        assert moving and moving == bb[:len(moving)], "moving functions are not B's head"
        bb = bb[len(moving):]
        ba = ba + moving
        giver_head, recv = hb, "a"
    for s, _ in moving:
        print("move %08X %s -> %s" % (addrs[s], s, b_unit if recv == "b" else a_unit))
    if not apply:
        return
    def fix(blks, unit):
        return [(s, re.sub(r'INCLUDE_ASM\("[^"]+",', 'INCLUDE_ASM("%s",' % unit, b)) for s, b in blks]
    ba, bb = fix(ba, a_unit), fix(bb, b_unit)
    def add_includes(head, giver):
        have = set(re.findall(r"^#include .*$", head, re.M))
        missing = [l for l in re.findall(r"^#include .*$", giver, re.M) if l not in have]
        if not missing:
            return head
        incs = list(re.finditer(r"^#include .*\n", head, re.M))
        k = incs[-1].end() if incs else 0
        return head[:k] + "\n".join(missing) + "\n" + head[k:]
    if recv == "b":
        hb = add_includes(hb, giver_head)
    else:
        ha = add_includes(ha, giver_head)
    open(pa, "w").write(ha.rstrip("\n") + "\n\n" + "\n".join(b for _, b in ba) + ("\n" + ra if ra else ""))
    open(pb, "w").write(hb.rstrip("\n") + "\n\n" + "\n".join(b for _, b in bb) + ("\n" + rb if rb else ""))
    y = y[:m.start(2)] + "%x" % (new - VRAM) + y[m.end(2):]
    open(YAML, "w").write(y)


if __name__ == "__main__":
    main()
