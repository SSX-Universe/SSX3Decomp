#!/usr/bin/env python3
"""Split the monolithic .rodata / .lit4 segments into per-unit pieces.

Each source file's constants are contiguous and in the same link order as its code. For every code unit
(cpp segment) this collects the constants its functions load, and keeps the units whose ranges are in
.text order (the longest increasing chain, so a stray reference can't scramble the layout). Each kept unit
gets the piece from its lowest referenced constant up to the first label after its highest one; data in
between units (used only by code still in asm segments, or not referenced at all) stays in unnamed
pieces. A .rodata piece becomes the unit's own `.rodata` (splat migrates it into INCLUDE_RODATA lines; run
scripts/place_rodata.py after a link). .data, .lit4 and .sdata pieces are plain asm segments named after
their unit (splat has no migration for them): the bytes and labels are unchanged, so the build stays
byte-identical, and a unit can later take its data into C++.

    python3 scripts/split_data.py <rodata|data|lit4|sdata>   print the plan
    python3 scripts/split_data.py rodata --apply    rewrite that section's line in config/ssx3_us.yaml
Run `python3 configure.py -c -o` first (it reads asm/) and scripts/verify_build.sh after.
"""
import bisect, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
YAML = os.path.join(ROOT, "config", "ssx3_us.yaml")
SYMS = os.path.join(ROOT, "config", "symbol_addrs.txt")
DELTA = 0xFF000
GP = 0x004A30F0
CLUSTER_GAP = 0x1000


def read_segments():
    segs = []
    for i, line in enumerate(open(YAML, encoding="utf-8").read().split("\n")):
        m = re.match(r"(\s*)- \[0x([0-9a-fA-F]+), (\w+)(?:, ([^\]]+))?\]", line)
        if m:
            segs.append(dict(line=i, indent=m.group(1), start=int(m.group(2), 16), kind=m.group(3),
                             name=(m.group(4) or "").strip()))
    return segs


def section_file(kind, start):
    p = os.path.join(ROOT, "asm", "data", "%X.%s.s" % (start, kind))
    return p if os.path.exists(p) else None


def labels(path):
    """Sorted VRAM addresses where a data label starts."""
    out, pending = [], False
    for line in open(path, encoding="utf-8", errors="replace"):
        if re.match(r"\s*(glabel|dlabel|jlabel) ", line):
            pending = True
            continue
        if pending:
            m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
            if m:
                out.append(int(m.group(1), 16))
                pending = False
    return sorted(set(out))


def symbol_table():
    syms = {}
    for line in open(SYMS, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return syms


def refs(text, syms):
    out = set()
    for sym in re.findall(r"%(?:hi|lo|gp_rel)\(([A-Za-z_][\w$]*)", text):
        m = re.match(r"(?:D|jtbl)_([0-9A-F]{8})$", sym)
        a = int(m.group(1), 16) if m else syms.get(sym)
        if a:
            out.add(a)
    for off in re.findall(r"(-?0x[0-9A-Fa-f]+)\(\$gp\)", text):
        out.add(GP + int(off, 16))
    return out


def longest_chain(items):
    """Longest subsequence of (lo, hi, unit) with each lo above the previous hi (items in .text order)."""
    best = [1] * len(items)
    prev = [-1] * len(items)
    for i in range(len(items)):
        for j in range(i):
            if items[j][1] < items[i][0] and best[j] + 1 > best[i]:
                best[i], prev[i] = best[j] + 1, j
    if not items:
        return []
    i = max(range(len(items)), key=lambda k: best[k])
    out = []
    while i >= 0:
        out.append(items[i])
        i = prev[i]
    return out[::-1]


def main():
    kind = sys.argv[1] if len(sys.argv) > 1 else "rodata"
    segs = read_segments()
    sec = next(s for s in segs if s["kind"] == kind and not s["name"])
    nxt = segs[segs.index(sec) + 1]["start"] if segs.index(sec) + 1 < len(segs) else None
    path = section_file(kind, sec["start"])
    if path:
        lab = labels(path)
    else:
        # the section is already cut into pieces: read the labels of every piece's file
        pieces = glob.glob(os.path.join(ROOT, "asm", "data", "**", f"*.{kind}.s"), recursive=True)
        if not pieces:
            sys.exit(f"no asm/data file for {kind} at 0x{sec['start']:X}; run configure.py -c -o first")
        lab = sorted({a for p in pieces for a in labels(p)})
    if kind != "rodata":
        # Cut only at 8-byte-aligned labels: the asm pieces use .align 3, and a piece that starts or ends off
        # alignment is padded or loses its trailing bytes, which moves everything after it.
        lab = [a for a in lab if a % 8 == 0]
    lo_v, hi_v = sec["start"] + DELTA, (nxt + DELTA) if nxt else lab[-1] + 1
    syms = symbol_table()

    unit_refs = {}
    users = {}
    for s in segs:
        if s["kind"] != "cpp":
            continue
        used = set()
        for p in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", s["name"], "*.s")):
            used |= {a for a in refs(open(p, encoding="utf-8", errors="replace").read(), syms) if lo_v <= a < hi_v}
        unit_refs[s["name"]] = used
        for a in used:
            users[a] = users.get(a, 0) + 1
    # also count references from code still in asm segments, so data they share with a unit isn't
    # taken as that unit's own
    for s in segs:
        if s["kind"] == "asm" and s["start"] < sec["start"]:
            p = os.path.join(ROOT, "asm", "%X.s" % s["start"])
            if os.path.exists(p):
                for chunk in re.split(r"\nglabel ", open(p, encoding="utf-8", errors="replace").read()):
                    for a in refs(chunk, syms):
                        if lo_v <= a < hi_v:
                            users[a] = users.get(a, 0) + 1

    items = []
    for s in segs:
        if s["kind"] != "cpp":
            continue
        used = {a for a in unit_refs[s["name"]] if users[a] == 1}
        if used:
            # a file's constants are contiguous: keep the biggest cluster (a stray reference to another
            # file's data would otherwise stretch the range over its neighbours)
            pts = sorted(used)
            clusters, cur = [], [pts[0]]
            for a in pts[1:]:
                if a - cur[-1] > CLUSTER_GAP:
                    clusters.append(cur)
                    cur = []
                cur.append(a)
            clusters.append(cur)
            best = max(clusters, key=len)
            items.append((best[0], best[-1], s["name"]))
    chain = longest_chain(items)
    pieces = []      # (vram start, unit or None)
    pos = lo_v
    for lo, hi, unit in chain:
        start = lab[bisect.bisect_right(lab, lo) - 1] if lab else lo
        if start < pos:
            continue
        if start > pos:
            pieces.append((pos, None))
        pieces.append((start, unit))
        i = bisect.bisect_right(lab, hi)
        pos = lab[i] if i < len(lab) else hi_v
        if pos >= hi_v:
            break
    if pos < hi_v:
        pieces.append((pos, None))
    named = [p for p in pieces if p[1]]
    print(f"{kind}: {len(items)} units reference it, {len(chain)} in order, {len(named)} named pieces")
    for v, u in (pieces if "--all" in sys.argv else pieces[:12]):
        print(f"   0x{v:08X} {u or '-'}")
    if "--apply" not in sys.argv:
        return
    only = sys.argv[sys.argv.index("--only") + 1].split(",") if "--only" in sys.argv else None
    if only:
        # keep the other units' pieces unnamed: merge them into the neighbouring unnamed pieces
        merged = []
        for v, u in pieces:
            u = u if u in only else None
            if merged and merged[-1][1] is None and u is None:
                continue
            merged.append((v, u))
        pieces = merged
    lines = open(YAML, encoding="utf-8").read().split("\n")
    new = []
    for v, u in pieces:
        off = v - DELTA
        # a .rodata piece named after a code unit is that unit's own section (splat's rodata migration); splat
        # has no migration for the other data sections, so their pieces stay plain asm segments named after
        # the unit (same bytes and labels, linked in the same place)
        if u:
            new.append(f"{sec['indent']}- [0x{off:x}, " + (f".{kind}, {u}]" if kind == "rodata" else f"{kind}, {u}]"))
        else:
            new.append(f"{sec['indent']}- [0x{off:x}, {kind}]")
    lines[sec["line"]:sec["line"] + 1] = new
    open(YAML, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
    print(f"wrote {len(new)} {kind} pieces")


if __name__ == "__main__":
    main()
