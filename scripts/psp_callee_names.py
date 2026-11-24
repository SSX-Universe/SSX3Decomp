#!/usr/bin/env python3
"""Name unnamed PS2 callees from the PSP debug build by aligning call sequences.

For each PS2 function whose mangled name is a unique PSP function, take the ordered list of jal targets on
both sides. On the PSP side, drop calls that retail PS2 compiles away: asserts and inline (linkonce)
functions. If the two lists are the same length and every already-named PS2 callee agrees with its PSP
counterpart, each unnamed (func_) or placeholder PS2 callee gets the PSP callee's name. A name is proposed
only if every alignment that touches that address agrees.

Proposals are only a lead: also check the PS2/PSP size ratio (0.08-1.3, as psp_align_names.py does) and
that a placeholder's class/method agrees with the new name before applying them with rename_symbol.py.

    python3 scripts/psp_callee_names.py        proposals on stdout: old name, new name, votes, one caller
"""
import os, re, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import psp_align_names as pan   # mangler + PSP map reader
import psp_disasm as pd
import struct

pan.ROOT = ROOT
pan.load_enums()
PSP_TEXT_END = pan.PSP_TEXT_END
SKIP_PSP = ("bxFailAssert", "_bxBreak", "bxBreak")

# ---- PSP: functions, mangled names, call lists
funcs = pd.load_map(os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.map"))
by_addr = {a: (s, n) for a, s, n in funcs}
mangled_of = {}
for a, s, n in funcs:
    if "(" not in n:
        mangled_of[a] = n          # C function: unmangled
        continue
    try:
        mangled_of[a] = pan.mangle(n)
    except Exception:
        mangled_of[a] = None
index = defaultdict(list)
for a, m in mangled_of.items():
    if m and a < PSP_TEXT_END:
        index[m].append(a)

d, taddr, toff, tsize = pd.text_section(os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.prx"))


def psp_calls(a):
    size = by_addr[a][0]
    out = []
    for off in range(0, size, 4):
        pos = toff + (a - taddr) + off
        if pos + 4 > len(d):
            break
        ins, = struct.unpack_from("<I", d, pos)
        if ins >> 26 == 3:
            t = ((a + off) & 0xF0000000) | ((ins & 0x3FFFFFF) << 2)
            name = by_addr.get(t, (0, None))[1]
            if name is None or name.startswith(SKIP_PSP) or t >= PSP_TEXT_END:
                continue
            out.append((t, mangled_of.get(t)))
    return out


# ---- PS2: call lists per function, from all asm
ps2_calls = defaultdict(list)
glabel = re.compile(r"^\s*glabel (\S+)")
jal = re.compile(r"\bjal\s+(\S+)")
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
                ps2_calls.setdefault(cur, [])
                continue
            m = jal.search(line)
            if m and cur:
                ps2_calls[cur].append(m.group(1))

ps2_names = set(ps2_calls)


def is_placeholder(n):
    return n.startswith("func_") or ("__" not in n and "_" in n and n[0] == "c" and n[1:2].isupper())


votes = defaultdict(lambda: defaultdict(list))
for caller, calls in ps2_calls.items():
    if caller not in index or len(index[caller]) != 1:
        continue
    pc = psp_calls(index[caller][0])
    if len(pc) != len(calls) or not calls:
        continue
    agree = 0
    bad = False
    for n2, (t, m) in zip(calls, pc):
        if is_placeholder(n2):
            continue
        if m == n2:
            agree += 1
        else:
            bad = True
            break
    if bad or agree == 0:
        continue
    for n2, (t, m) in zip(calls, pc):
        if is_placeholder(n2) and m and m != n2:
            votes[n2][m].append(caller)

for old, cands in sorted(votes.items()):
    if len(cands) != 1:
        continue
    new, callers = next(iter(cands.items()))
    if new in ps2_names:
        continue
    print(f"{old}\t{new}\t{len(callers)}\t{callers[0]}")
