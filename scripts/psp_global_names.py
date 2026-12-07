#!/usr/bin/env python3
"""Propose PSP names for unnamed PS2 global variables.

A function that has the same (mangled) name in the PS2 build and in the SSX On Tour PSP debug build uses the
same globals in both. For every such function this collects

    PS2: the data addresses it refers to (%hi/%lo/%gp_rel symbols and raw $gp offsets in asm/) that lie in
         .data/.sdata/.sbss/.bss
    PSP: the data addresses its lui+offset pairs form, looked up in the Ghidra data export (name, size)

and counts, for each pair (PS2 address, PSP variable), the functions that use both. A PS2 address gets the PSP
variable's name when the two are used by nearly the same set of shared functions (Jaccard >= MIN_JACCARD), in
at least MIN_FUNCS of them, each is the other's best partner, and the runner-up is clearly worse. PS2 globals
that already have names are run through the same vote as a check: the script prints how many of them come out
with their own name.

Class statics are named the GCC 2.95 way (`_12cGameModeMan$instance`), other variables by their plain name.
Proposals are leads: the PSP is a later game, so check the type and a few uses before trusting an odd one.

    python3 scripts/psp_global_names.py                 proposals: PS2 address, old name, new name, funcs, jaccard
    python3 scripts/psp_global_names.py --names-file F  also write '<address> <name>' lines
    python3 scripts/psp_global_names.py --min-funcs 1   also take pairs seen in a single shared function
Run `python3 configure.py -c -o` first (it reads asm/).
"""
import bisect, json, os, re, struct, subprocess, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import psp_disasm as pd  # noqa: E402
import psp_align_names as pan  # noqa: E402

EXPORT_NAME = os.path.join("disc_psp", "agent_export", "data.jsonl")


def find_export():
    """The PSP Ghidra data export (SSXOnTour_PSP/data.jsonl): $PSP_DATA_EXPORT, this checkout's
    disc_psp/agent_export/, the main checkout's (for worktrees), or the manager PC's C:\\Ghidra export."""
    paths = [os.environ.get("PSP_DATA_EXPORT"), os.path.join(ROOT, EXPORT_NAME)]
    try:
        common = subprocess.run(["git", "rev-parse", "--git-common-dir"], cwd=ROOT, capture_output=True,
                                text=True).stdout.strip()
        if common:
            paths.append(os.path.join(os.path.dirname(os.path.abspath(os.path.join(ROOT, common))), EXPORT_NAME))
    except OSError:
        pass
    paths.append("/mnt/c/Ghidra/agent_export/SSXOnTour_PSP/data.jsonl")
    for path in paths:
        if path and os.path.exists(path):
            return path
    sys.exit("PSP data export not found; copy SSXOnTour_PSP/data.jsonl to one of:\n  "
             + "\n  ".join(p for p in paths if p))
GP = 0x004A30F0
DATA_SECTIONS = [(0x0043CE00, 0x0043CE00 + 0x19A0C), (0x004A0E80, 0x004A0E80 + 0x3D74),
                 (0x004A4C00, 0x004A4C00 + 0xFBC), (0x004A5C00, 0x004A5C00 + 0x98EDC)]
MIN_JACCARD = 0.6
MIN_FUNCS = int(sys.argv[sys.argv.index("--min-funcs") + 1]) if "--min-funcs" in sys.argv else 2
PLACEHOLDER = re.compile(r"^(D|jtbl|lit|literal)_[0-9A-Fa-f]{8}$")
psp_addr = {}
GHIDRA_AUTO = re.compile(r"^(DAT|s|PTR|u|switchD|switchdataD|UNK|FLOAT|INT|BYTE|LAB|caseD)_")


def psp_variable_name(sym):
    """GCC 2.95 name for a PSP data symbol: `__0d<L>Class<L>member` (SN static member) -> _<n>Class$member."""
    m = re.match(r"__0d([A-Z])(.+)$", sym)
    if m:
        n = ord(m.group(1)) - ord("A")
        cls, rest = m.group(2)[:n], m.group(2)[n:]
        if rest and ord(rest[0]) - ord("A") == len(rest) - 1 and re.match(r"[A-Za-z_]\w*$", cls):
            return "_%d%s$%s" % (len(cls), cls, rest[1:])
        return None
    return sym if re.match(r"[A-Za-z_]\w*$", sym) and not sym.startswith("__") else None


def load_psp():
    objs = []
    for line in open(find_export(), encoding="utf-8", errors="replace"):
        x = json.loads(line)
        if x.get("section") not in (".data", ".bss", ".linkonce.d") or GHIDRA_AUTO.match(x["name"]):
            continue
        name = psp_variable_name(x["name"])
        if name:
            objs.append((int(x["addr"], 16), max(int(x.get("size") or 1), 1), name))
            psp_addr.setdefault(name, int(x["addr"], 16))
    objs.sort()
    starts = [o[0] for o in objs]
    pan.ROOT = ROOT
    pan.load_enums()
    funcs = pd.load_map(os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.map"))
    d, taddr, toff, tsize = pd.text_section(os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.prx"))
    uses = {}
    for a, size, n in funcs:
        if a >= pan.PSP_TEXT_END:
            continue
        try:
            mname = pan.mangle(n) if "(" in n else n
        except Exception:
            continue
        hi, used = {}, set()
        for off in range(0, size, 4):
            pos = toff + (a - taddr) + off
            if pos + 4 > len(d):
                break
            ins, = struct.unpack_from("<I", d, pos)
            op, rs, rt, imm = ins >> 26, (ins >> 21) & 31, (ins >> 16) & 31, ins & 0xFFFF
            if op == 0x0F:
                hi[rt] = imm << 16
                continue
            if rs in hi and (op == 9 or 0x20 <= op <= 0x3F):
                addr = (hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
                i = bisect.bisect_right(starts, addr) - 1
                if i >= 0 and objs[i][0] <= addr < objs[i][0] + objs[i][1]:
                    used.add(objs[i][2])
            if op == 9 or op == 0x0D or 0x20 <= op <= 0x27:      # rt overwritten
                hi.pop(rt, None)
            elif op == 0 or op == 3:
                hi.clear() if op == 3 else hi.pop((ins >> 11) & 31, None)
        if used:
            uses.setdefault(mname, set()).update(used)
    return uses


def load_ps2():
    names, sized = {}, []
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)", line)
        if not m or "type:func" in m.group(3):
            continue
        a = int(m.group(2), 16)
        names[a] = m.group(1)
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if sz:
            sized.append((a, a + int(sz.group(1), 16)))
    sized.sort()
    sstarts = [s[0] for s in sized]
    by_name = {v: k for k, v in names.items()}

    def base(a):
        i = bisect.bisect_right(sstarts, a) - 1
        return sized[i][0] if i >= 0 and sized[i][0] <= a < sized[i][1] else a

    uses = {}
    glabel = re.compile(r"^\s*(?:glabel|nonmatching) ([^\s,]+)")
    symref = re.compile(r"%(?:hi|lo|gp_rel)\(([A-Za-z_$][\w$]*)")
    gpref = re.compile(r"(-?0x[0-9A-Fa-f]+)\(\$gp\)")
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
                    continue
                if not cur:
                    continue
                addrs = []
                for s in symref.findall(line):
                    pm = re.match(r"D_([0-9A-F]{8})$", s)
                    a = int(pm.group(1), 16) if pm else by_name.get(s)
                    if a:
                        addrs.append(a)
                for off in gpref.findall(line):
                    addrs.append(GP + int(off, 16))
                for a in addrs:
                    if any(lo <= a < hi for lo, hi in DATA_SECTIONS):
                        uses.setdefault(cur, set()).add(base(a))
    return uses, names


def main():
    psp = load_psp()
    ps2, names = load_ps2()
    shared = sorted(set(psp) & set(ps2))
    by_name = {v: k for k, v in names.items() if not PLACEHOLDER.match(v)}
    users = defaultdict(list)
    for f in shared:
        for q in psp[f]:
            if "__vtbl" not in q:
                users[q].append(f)
    cands = {q: set.intersection(*(ps2[f] for f in fs)) for q, fs in users.items()}

    def solve(seed):
        assigned = dict(seed)                      # PSP name -> PS2 address
        how = {}
        while True:
            used = set(assigned.values())
            new = {}
            groups = defaultdict(list)
            for q, c in cands.items():
                if q in assigned:
                    continue
                c = c - used
                if len(c) == 1 and len(users[q]) >= MIN_FUNCS:
                    new.setdefault(next(iter(c)), []).append((q, "only"))
                elif len(c) > 1:
                    groups[frozenset(c)].append(q)
            for c, qs in groups.items():
                # k variables always used together, k addresses left: pair them in address order
                if len(qs) == len(c) and min(len(users[q]) for q in qs) >= MIN_FUNCS and len(qs) <= 8:
                    for q, a in zip(sorted(qs, key=lambda q: psp_addr[q]), sorted(c)):
                        new.setdefault(a, []).append((q, "order"))
            new = {a: v[0] for a, v in new.items() if len(v) == 1}
            if not new:
                return assigned, how
            for a, (q, h) in new.items():
                assigned[q] = a
                how[q] = h

    # check: solve from nothing and compare with the names the PS2 globals already have
    blind, _ = solve({})
    good = [q for q, a in blind.items() if q in by_name and by_name[q] == a]
    bad = [(q, a) for q, a in blind.items() if (q in by_name and by_name[q] != a) or
           (q not in by_name and a in names and not PLACEHOLDER.match(names[a]))]
    print("%d shared functions use %d PSP variables; blind check against existing names: %d agree, %d disagree"
          % (len(shared), len(users), len(good), len(bad)))
    if "-v" in sys.argv:
        for q, a in bad:
            print("  check: vote puts %s at 0x%08X (%s)" % (q, a, names.get(a, "-")))
    seed = {q: a for q, a in by_name.items() if q in cands}
    final, how = solve(seed)
    out = [(a, names.get(a, "-"), q, len(users[q]), how[q]) for q, a in final.items()
           if q in how and (a not in names or PLACEHOLDER.match(names[a])) and q not in by_name]
    for a, old, q, c, h in sorted(out):
        print("0x%08X %-14s %-52s %3d %s" % (a, old, q, c, h))
    print("%d proposals" % len(out))
    if "--names-file" in sys.argv:
        with open(sys.argv[sys.argv.index("--names-file") + 1], "w") as fh:
            for a, old, q, c, h in sorted(out):
                fh.write("0x%08X %s\n" % (a, q))


if __name__ == "__main__":
    main()
