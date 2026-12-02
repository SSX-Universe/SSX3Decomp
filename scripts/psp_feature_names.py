#!/usr/bin/env python3
"""Propose PSP names for unnamed PS2 functions by comparing their named neighbours in the call graph.

psp_callee_names.py needs a caller whose whole call list lines up with the PSP one; this script is looser.
For every unnamed PS2 function (func_XXXXXXXX, or a func_ placeholder with a class) it collects

    callees: the named functions it calls          callers: the named functions that call it

and does the same for every PSP debug-build function (map names mangled the GCC 2.95 way). The PSP build
isn't optimised, so it calls inline helpers the PS2 code has folded in: the callee score is containment
(how many of the PS2 function's named callees the PSP function also calls), not overlap. Callers count the
same way. A PSP function qualifies only if

  - its mangled name isn't already a PS2 symbol,
  - its class agrees with the placeholder's class, when the placeholder has one,
  - it shares at least MIN_SHARED named neighbours and covers at least MIN_COVER of the PS2 function's,
  - the PS2/PSP size ratio is between 0.08 and 1.3 (as psp_align_names.py),
  - and the runner-up scores clearly lower.

Proposals are leads, not proof: read both functions before renaming (scripts/psp_disasm.py, the PS2 asm).

    python3 scripts/psp_feature_names.py              proposals: address, old, new, shared, cover, size ratio
    python3 scripts/psp_feature_names.py --names-file F   also write '<address> <name>' lines for rename_symbol.py
"""
import os, re, struct, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import psp_disasm as pd  # noqa: E402
import psp_align_names as pan  # noqa: E402

MIN_SHARED = 3
MIN_COVER = 0.75
SKIP_PSP = ("bxFailAssert", "_bxBreak", "bxBreak")

pan.ROOT = ROOT
pan.load_enums()

# ---- PSP functions, mangled names and call graph
funcs = pd.load_map(os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.map"))
by_addr = {a: (s, n) for a, s, n in funcs}
mangled = {}
for a, s, n in funcs:
    if a >= pan.PSP_TEXT_END:
        continue
    if "(" not in n:
        mangled[a] = n
        continue
    try:
        mangled[a] = pan.mangle(n)
    except Exception:
        pass
d, taddr, toff, tsize = pd.text_section(os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.prx"))
psp_callees = defaultdict(set)
psp_callers = defaultdict(set)
for a in mangled:
    size = by_addr[a][0]
    for off in range(0, size, 4):
        pos = toff + (a - taddr) + off
        if pos + 4 > len(d):
            break
        ins, = struct.unpack_from("<I", d, pos)
        if ins >> 26 != 3:
            continue
        t = ((a + off) & 0xF0000000) | ((ins & 0x3FFFFFF) << 2)
        if t not in mangled or by_addr[t][1].startswith(SKIP_PSP):
            continue
        psp_callees[a].add(mangled[t])
        psp_callers[t].add(mangled[a])

# ---- PS2 functions, sizes and call graph (from the generated asm)
syms = {}
for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt")):
    m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);", line)
    if m:
        syms[m.group(1)] = int(m.group(2), 16)
ps2_callees = defaultdict(set)
ps2_callers = defaultdict(set)
ps2_size = {}
glabel = re.compile(r"^\s*(?:glabel|nonmatching) ([^\s,]+)(?:, (0x[0-9A-Fa-f]+))?")
jal = re.compile(r"\bjal\s+([A-Za-z_$][\w$]*)\s*$")
for dirpath, _, files in os.walk(os.path.join(ROOT, "asm"), followlinks=True):
    if "data" in dirpath.split(os.sep):
        continue
    for f in files:
        if not f.endswith(".s"):
            continue
        cur = None
        for line in open(os.path.join(dirpath, f), encoding="utf-8", errors="replace"):
            m = glabel.match(line)
            if m:
                cur = m.group(1)
                if m.group(2):
                    ps2_size[cur] = int(m.group(2), 16)
                continue
            m = jal.search(line)
            if m and cur:
                ps2_callees[cur].add(m.group(1))
                ps2_callers[m.group(1)].add(cur)


def unnamed(n):
    return n.startswith("func_")


def placeholder_class(n):
    m = re.match(r"func_[0-9A-Fa-f]{8}__(?:C)?(\d+)([A-Za-z_]\w*)", n)
    if not m:
        return None
    return m.group(2)[:int(m.group(1))]


def psp_class(mname):
    m = re.match(r".+?__(?:C)?(\d+)([A-Za-z_]\w*)", mname)
    return m.group(2)[:int(m.group(1))] if m else None


ps2_names = set(syms) | set(ps2_size)
# candidate index: named neighbour -> PSP functions that have it
by_neighbour = defaultdict(set)
for a in mangled:
    if mangled[a] in ps2_names:
        continue
    for n in psp_callees[a]:
        by_neighbour[("e", n)].add(a)
    for n in psp_callers[a]:
        by_neighbour[("r", n)].add(a)

proposals = []
for name in sorted(set(ps2_callees) | set(ps2_callers)):
    if not unnamed(name):
        continue
    feats = {("e", n) for n in ps2_callees.get(name, ()) if not unnamed(n)} | \
            {("r", n) for n in ps2_callers.get(name, ()) if not unnamed(n)}
    if len(feats) < MIN_SHARED:
        continue
    cls = placeholder_class(name)
    scores = defaultdict(int)
    for f in feats:
        for a in by_neighbour.get(f, ()):
            scores[a] += 1
    ranked = []
    for a, shared in scores.items():
        if cls and psp_class(mangled[a]) != cls:
            continue
        ranked.append((shared / len(feats), shared, a))
    ranked.sort(reverse=True)
    if not ranked:
        continue
    cover, shared, a = ranked[0]
    if shared < MIN_SHARED or cover < MIN_COVER:
        continue
    if len(ranked) > 1 and ranked[1][0] >= cover * 0.75:
        continue
    addr = syms.get(name)
    if addr is None:
        m = re.match(r"func_([0-9A-Fa-f]{8})", name)
        addr = int(m.group(1), 16)
    psize = by_addr[a][0]
    ratio = ps2_size.get(name, 0) / psize if psize else 0
    if not 0.08 <= ratio <= 1.3:
        continue
    proposals.append((addr, name, mangled[a], shared, cover, ratio))

# a PSP name proposed for two PS2 functions is dropped
count = defaultdict(int)
for p in proposals:
    count[p[2]] += 1
proposals = [p for p in proposals if count[p[2]] == 1]
for addr, old, new, shared, cover, ratio in proposals:
    print(f"0x{addr:08X}\t{old}\t{new}\t{shared}\t{cover:.2f}\t{ratio:.2f}")
print(f"{len(proposals)} proposals", file=sys.stderr)
if "--names-file" in sys.argv:
    with open(sys.argv[sys.argv.index("--names-file") + 1], "w") as fh:
        for addr, old, new, *_ in proposals:
            fh.write(f"0x{addr:08X} {new}\n")
