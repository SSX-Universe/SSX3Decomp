#!/usr/bin/env python3
"""Place functions that are still in `asm` segments (or one-function _Unknown stubs) into real source files.

Only game code is considered (after crt0, up to the end of world/, where the libraries start). A function
is placed in a file on evidence:
  1. class: its mangled class already lives in exactly one existing unit, or its name matches a known
     source file (cRiderHandler -> ai/riderhandler; files from src/ and the prototype list in src/readme.md),
     or the PSP debug info puts every function of that class in one source file (psp_class_srcfiles.tsv);
  2. constants: it loads a string, jump table or float constant that lies inside the .rodata or .lit4
     range used by one file's known functions (each file's constants are contiguous, in link order);
  3. callers: every placed function that calls it is in the same file (a static helper).
Files must stay contiguous in .text, so a function can only join a file whose code is next to it: the
existing unit just before or after its gap, or a new file seeded inside the gap. Unplaced functions
between two different files stay in asm. Functions between two pieces of the same file go with it.

    python3 scripts/propose_splits.py            write the plan to docs/split_proposals.txt
    python3 scripts/propose_splits.py --apply    apply it: edit config/ssx3_us.yaml and the .cpp files
    ... --only unit[,unit...]                     plan/apply only placements into these units
Run `python3 configure.py -c -o` and scripts/verify_build.sh afterwards.
"""
import glob, os, re, sys
from collections import defaultdict, Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
YAML = os.path.join(ROOT, "config", "ssx3_us.yaml")
SYMS = os.path.join(ROOT, "config", "symbol_addrs.txt")
OUT = os.path.join(ROOT, "docs", "split_proposals.txt")
DELTA = 0xFF000            # VRAM = file offset + DELTA in the main segment
GP = 0x004A30F0
GAME_START = 0x1218        # file offsets: after sce/crt0 ...
GAME_END = 0x2AEDC0        # ... up to the end of world/wscriptcache (the RCMP movie library follows)


# ---------------------------------------------------------------- names

def _first_class(rest):
    if rest.startswith("C"):
        rest = rest[1:]
    m = re.match(r"Q(?:_(\d+)_|(\d))", rest)
    if m:
        rest = rest[m.end():]
    m = re.match(r"(\d+)", rest)
    if not m:
        return None
    n = int(m.group(1))
    cls = rest[m.end():m.end() + n]
    return cls if len(cls) == n and re.match(r"[A-Za-z_]\w*$", cls) else None


def class_of(name):
    """Outer class of a GCC 2.95 mangled member function name, or None."""
    if name.startswith("_$_"):
        return _first_class(name[3:])
    m = re.match(r"__[a-z]{2,3}__", name)
    if m:
        return _first_class(name[m.end():])
    if name.startswith("__"):
        return _first_class(name[2:])
    m = re.search(r"[^_]__(?=[0-9CQ])", name)
    if m:
        return _first_class(name[m.end():])
    m = re.match(r"([ct][A-Z][A-Za-z0-9]*)_[A-Za-z]", name)   # unmangled "cClass_method" placeholders
    return m.group(1) if m else None


def known_files():
    files = set()
    for f in glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True):
        rel = os.path.relpath(f, os.path.join(ROOT, "src"))[:-4].replace("\\", "/")
        if not rel.startswith("_Unknown"):
            files.add(rel)
    readme = os.path.join(ROOT, "src", "readme.md")
    if os.path.exists(readme):
        for line in open(readme, encoding="utf-8", errors="replace"):
            line = line.strip()
            if line.endswith(".cpp") and "/" in line:
                files.add(line[:-4])
    return files


PSP_CLASS_FILES = "/mnt/c/Ghidra/agent_export/SSXOnTour_PSP/dwarf/psp_class_srcfiles.tsv"


def psp_class_files():
    """class -> source file (without .cpp), for classes whose PSP functions all lie in one file."""
    out = {}
    if not os.path.exists(PSP_CLASS_FILES):
        return out
    for line in open(PSP_CLASS_FILES, encoding="utf-8", errors="replace"):
        parts = line.rstrip("\n").split("\t")
        # psp*.cpp files are the PSP platform layer; the PS2 has its own (ps2*) code there
        if len(parts) >= 4 and parts[2].isdigit() and parts[2] == parts[3] and parts[1].endswith(".cpp") \
                and not os.path.basename(parts[1]).startswith("psp"):
            out[parts[0]] = parts[1][:-4]
    return out


def load_symbols():
    by_name = {}
    for line in open(SYMS, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            by_name[m.group(1)] = int(m.group(2), 16)
    return by_name


# ---------------------------------------------------------------- segments and functions

def read_yaml():
    lines = open(YAML, encoding="utf-8").read().split("\n")
    segs = []
    for i, line in enumerate(lines):
        m = re.match(r"(\s*)- \[0x([0-9a-fA-F]+), (\w+)(?:, ([^\]]+))?\](.*)$", line)
        if m:
            segs.append(dict(line=i, indent=m.group(1), start=int(m.group(2), 16), kind=m.group(3),
                             name=(m.group(4) or "").strip(), tail=m.group(5)))
    return lines, segs


def parse_functions(path):
    """[(vram, name, text)] for every glabel'd function in an asm file."""
    out = []
    cur, buf, addr = None, [], None
    for line in open(path, encoding="utf-8", errors="replace"):
        m = re.match(r"glabel (\S+)", line)
        if m:
            if cur is not None and addr is not None:
                out.append((addr, cur, "".join(buf)))
            cur, buf, addr = m.group(1), [], None
            continue
        if cur is None:
            continue
        if addr is None:
            m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
            if m:
                addr = int(m.group(1), 16)
        buf.append(line)
    if cur is not None and addr is not None:
        out.append((addr, cur, "".join(buf)))
    return out


def unit_functions(unit):
    out = []
    for p in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", unit, "*.s")):
        out.extend(parse_functions(p))
    return sorted(out)


def data_ranges():
    """Address ranges of .rodata and .lit4 (file-local constants)."""
    files = []
    for p in glob.glob(os.path.join(ROOT, "asm", "data", "*.s")):
        m = re.match(r"([0-9A-F]+)\.(\w+)\.s$", os.path.basename(p))
        if m:
            files.append((int(m.group(1), 16) + DELTA, m.group(2)))
    files.sort()
    ranges = []
    for a, kind in files:
        if kind in ("rodata", "lit4"):
            # the section ends at the last address its asm file mentions
            p = os.path.join(ROOT, "asm", "data", "%X.%s.s" % (a - DELTA, kind))
            end = a
            for line in open(p, encoding="utf-8", errors="replace"):
                m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
                if m:
                    end = int(m.group(1), 16) + 4
            ranges.append((a, end, kind))
    return ranges


def const_refs(text, syms, ranges):
    addrs = set()
    for sym in re.findall(r"%(?:hi|lo)\(([A-Za-z_][\w$]*)", text):
        m = re.match(r"(?:D|jtbl)_([0-9A-F]{8})$", sym)
        a = int(m.group(1), 16) if m else syms.get(sym)
        if a:
            addrs.add(a)
    for off in re.findall(r"(-0x[0-9A-Fa-f]+)\(\$gp\)", text):
        addrs.add(GP + int(off, 16))
    out = set()
    for a in addrs:
        for lo, hi, kind in ranges:
            if lo <= a < hi:
                out.add((kind, a))
    return out


def calls(text):
    return set(re.findall(r"\bjal\s+([A-Za-z_][\w$]*)", text))


# ---------------------------------------------------------------- planning

def load_july17():
    """--july17 <tsv>: retail_addr, retail_name, file, how, tier (tier A rows only)."""
    if "--july17" not in sys.argv:
        return {}
    path = sys.argv[sys.argv.index("--july17") + 1]
    out = {}
    import csv
    with open(path, encoding="utf-8-sig") as fh:
        for row in csv.DictReader(fh, delimiter="\t"):
            if row.get("tier", "A") == "A":
                out[int(row["retail_addr"], 16)] = row["file"]
    return out


def load_psp():
    """--psp <tsv>: addr, file, how (seeds from ~/worker-tools/place_by_psp.py: the function's PSP twin lives in
    that source file). Only units that already exist; handled like the July 17 seeds."""
    if "--psp" not in sys.argv:
        return {}
    path = sys.argv[sys.argv.index("--psp") + 1]
    out = {}
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            p = line.rstrip("\n").split("\t")
            if len(p) >= 2 and p[0].startswith("0x"):
                out[int(p[0], 16)] = p[1]
    return out


# July 17 file names that differ from existing unit names (same file, named differently in this repo)
UNIT_ALIAS = {"bx/dlmalloc": "bx/dynamicmem"}
JULY17 = load_july17()
PSPSEEDS = load_psp()
PSP_NEWFILES = "--psp-newfiles" in sys.argv   # w2 split pass: a seed may start a new file inside the gap (reviewed by hand)


def plan():
    lines, segs = read_yaml()
    syms = load_symbols()
    ranges = data_ranges()
    files = known_files()
    by_base = defaultdict(list)
    for f in files:
        by_base[os.path.basename(f).lower()].append(f)

    game = [s for s in segs if GAME_START <= s["start"] < GAME_END]
    for i, s in enumerate(game):
        s["end"] = game[i + 1]["start"] if i + 1 < len(game) else GAME_END
        s["real"] = s["kind"] == "cpp" and not s["name"].startswith("_Unknown")
    seg_units = {s["name"] for s in segs if s["kind"] == "cpp" and not s["name"].startswith("_Unknown")}

    # functions: owner known for real units
    funcs = []   # dict(addr, name, text, owner, seg)
    cls_units = defaultdict(Counter)
    for s in game:
        if s["real"]:
            for a, n, t in unit_functions(s["name"]):
                funcs.append(dict(addr=a, name=n, text=t, owner=s["name"], seg=s, fixed=True))
                c = class_of(n)
                if c:
                    cls_units[c][s["name"]] += 1
        elif s["kind"] == "asm":
            p = os.path.join(ROOT, "asm", "%X.s" % s["start"])
            for a, n, t in parse_functions(p) if os.path.exists(p) else []:
                funcs.append(dict(addr=a, name=n, text=t, owner=None, seg=s, fixed=False))
        elif s["kind"] == "cpp":   # _Unknown stub
            for a, n, t in unit_functions(s["name"]):
                funcs.append(dict(addr=a, name=n, text=t, owner=None, seg=s, fixed=False))
    funcs.sort(key=lambda f: f["addr"])
    learned = {c: next(iter(u)) for c, u in cls_units.items() if len(u) == 1}
    psp_files = psp_class_files()

    def class_file(name):
        c = class_of(name)
        if not c:
            return None
        if c in learned:
            return learned[c]
        if c in cls_units:          # class spread over several units: no single answer
            return None
        base = c[1:].lower() if len(c) > 1 and c[0] in "ct" and c[1].isupper() else c.lower()
        cands = by_base.get(base, [])
        if len(cands) == 1:
            return cands[0]
        return psp_files.get(c)

    # gaps: maximal runs of non-fixed functions between fixed units
    gaps, cur = [], None
    prev_owner = None
    for f in funcs:
        if f["fixed"]:
            if cur:
                cur["right"] = f["owner"]
                gaps.append(cur)
                cur = None
            prev_owner = f["owner"]
        else:
            if cur is None:
                cur = dict(left=prev_owner, right=None, funcs=[])
            cur["funcs"].append(f)
    if cur:
        gaps.append(cur)

    # seeds by class
    for g in gaps:
        for f in g["funcs"]:
            u = class_file(f["name"])
            if u and (u not in seg_units or u in (g["left"], g["right"])):
                f["owner"] = u
                f["why"] = "class"

    # seeds from the July 17 prototype alignment (optional: --july17 <tsv>). Each row places a retail
    # function in the file its matched July 17 function's asserts name (tier A = unique match to an
    # assert-backed file, ~94% agreement with existing units). Same rules as class seeds; the contiguity
    # resolution below still decides.
    if JULY17:
        for g in gaps:
            for f in g["funcs"]:
                u = JULY17.get(f["addr"])
                if f["owner"] or not u:
                    continue
                u = UNIT_ALIAS.get(u, u)
                if u not in seg_units or u in (g["left"], g["right"]):
                    f["owner"] = u
                    f["why"] = "july17"

    # seeds from the PSP twin's source file (--psp), only into a unit next to the gap
    for g in gaps:
        for f in g["funcs"]:
            u = PSPSEEDS.get(f["addr"])
            if f["owner"] or not u:
                continue
            if u in (g["left"], g["right"]) or (u not in seg_units and PSP_NEWFILES):
                f["owner"] = u
                f["why"] = "psp"

    # constant ranges per file, from functions with an owner
    # Constants used by placed functions, per section. A constant used by several files is shared
    # (a common float such as 1.0 can be pooled) and tells nothing.
    import bisect
    users = defaultdict(set)
    for f in funcs:
        f["consts"] = const_refs(f["text"], syms, ranges)
        if f["owner"]:
            for ref in f["consts"]:
                users[ref].add(f["owner"])
    known = defaultdict(list)       # section -> sorted [(addr, unit)]
    for (kind, a), us in users.items():
        if len(us) == 1:
            known[kind].append((a, next(iter(us))))
    for k in known:
        known[k].sort()
    keys = {k: [a for a, _ in v] for k, v in known.items()}

    def const_file(ref):
        """The file whose own constants surround this one on both sides."""
        kind, addr = ref
        lst, ks = known.get(kind, []), keys.get(kind, [])
        i = bisect.bisect_left(ks, addr)
        if i < len(ks) and ks[i] == addr:
            return lst[i][1]
        if 0 < i < len(ks) and lst[i - 1][1] == lst[i][1]:
            return lst[i][1]
        return None

    # Classes each file is known to contain. A named function of another class is "foreign" to a file:
    # it may only be placed there by constants, never by callers or by lying between, and it stops
    # filling across it (a file usually holds one class plus helpers; other classes have their own file).
    file_classes = defaultdict(set)
    for f in funcs:
        if f["owner"] and (f["fixed"] or f.get("why") == "class"):
            c = class_of(f["name"])
            if c:
                file_classes[f["owner"]].add(c)
    owned_elsewhere = set(cls_units)

    def foreign(f, u):
        """A named function that doesn't belong to u's classes: another class, or a named C function
        (HUFF_encode). Only func_ placeholders and u's own classes can be filled in by position."""
        c = class_of(f["name"])
        if c is None:
            return not f["name"].startswith("func_") and "__F" not in f["name"]
        return c not in file_classes[u]

    by_name = {f["name"]: f for f in funcs}
    callers = defaultdict(set)
    for f in funcs:
        for c in calls(f["text"]):
            callers[c].add(f["name"])

    for _ in range(4):
        changed = False
        for g in gaps:
            allowed = {g["left"], g["right"]} | {f["owner"] for f in g["funcs"] if f["owner"]}
            allowed.discard(None)
            for f in g["funcs"]:
                if f["owner"]:
                    continue
                votes = Counter()
                cvotes = Counter()
                c = class_of(f["name"])
                for a in f["consts"]:
                    u = const_file(a)
                    # constants never pull in a function of another class (cPSPConsoleConfig landed in
                    # util/menu that way)
                    if u in allowed and not (c and c not in file_classes[u]):
                        votes[u] += 2
                        cvotes[u] += 1
                owners = {by_name[x]["owner"] for x in callers.get(f["name"], ()) if x in by_name}
                if len(owners) == 1 and None not in owners:
                    u = next(iter(owners))
                    if u in allowed and not foreign(f, u):
                        votes[u] += 1
                if votes:
                    best = votes.most_common()
                    u = best[0][0]
                    if (len(best) == 1 or best[0][1] >= 2 * best[1][1]) and (cvotes[u] or not foreign(f, u)):
                        f["owner"] = u
                        f["why"] = "constants" if cvotes[u] else "callers"
                        changed = True
        if not changed:
            break

    # make each gap's labels contiguous: fill between equal labels, keep one cluster per file
    for g in gaps:
        fs = g["funcs"]
        labels = [f["owner"] for f in fs]
        ext = [g["left"]] + labels + [g["right"]]
        # fill Nones between equal neighbours (including the units around the gap)
        last = {}
        out = list(ext)
        idx_known = [(i, u) for i, u in enumerate(ext) if u]
        for (i, u), (j, v) in zip(idx_known, idx_known[1:]):
            if u == v and not any(foreign(fs[k - 1], u) for k in range(i + 1, j)):
                for k in range(i + 1, j):
                    out[k] = u
                    if fs[k - 1]["owner"] is None:
                        fs[k - 1]["why"] = "between"
        # each file keeps one contiguous run: an existing unit only the run touching it, a new file its
        # largest run
        runs = []
        for k, u in enumerate(out):
            if runs and runs[-1][0] == u:
                runs[-1][2] = k
            else:
                runs.append([u, k, k])
        def score(a, b):
            seeds = sum(1 for k in range(max(a, 1), min(b, len(fs)) + 1) if fs[k - 1].get("why") == "class")
            return (seeds, b - a)

        keep = {}
        for idx, (u, a, b) in enumerate(runs):
            if not u:
                continue
            if u in seg_units:
                ok = (u == g["left"] and a == 0) or (u == g["right"] and b == len(out) - 1)
                if ok:
                    keep[u] = idx
            elif u not in keep or score(a, b) > score(runs[keep[u]][1], runs[keep[u]][2]):
                keep[u] = idx
        for idx, (u, a, b) in enumerate(runs):
            if u and keep.get(u) != idx:
                for k in range(a, b + 1):
                    out[k] = None
        for f, u in zip(fs, out[1:-1]):
            if u is None:
                f["why"] = ""
            elif not f.get("why"):
                f["why"] = "between"
            f["owner"] = u

    # Across the whole of .text a new file gets one run (its best), and object files are named by
    # basename, so a new file can't share a basename with any other unit.
    taken = {s["name"].split("/")[-1].lower() for s in segs if s["kind"] == "cpp"}
    runs = defaultdict(list)          # new unit -> [(score, gap index)]
    for gi, g in enumerate(gaps):
        per = defaultdict(list)
        for f in g["funcs"]:
            if f["owner"] and f["owner"] not in seg_units:
                per[f["owner"]].append(f)
        for u, fl in per.items():
            runs[u].append(((sum(1 for f in fl if f.get("why") == "class"), len(fl)), gi))
    best_by_base = {}
    for u, rl in runs.items():
        score, gi = max(rl)
        base = u.split("/")[-1].lower()
        if base in taken:
            continue
        if base not in best_by_base or score > best_by_base[base][0]:
            best_by_base[base] = (score, u, gi)
    winners = {(u, gi) for _, u, gi in best_by_base.values()}
    for gi, g in enumerate(gaps):
        for f in g["funcs"]:
            if f["owner"] and f["owner"] not in seg_units and (f["owner"], gi) not in winners:
                f["owner"] = None
                f["why"] = ""
    return lines, segs, game, gaps


def report(gaps):
    placed = Counter()
    with open(OUT, "w", encoding="utf-8", newline="\n") as fh:
        total = sum(len(g["funcs"]) for g in gaps)
        n = sum(1 for g in gaps for f in g["funcs"] if f["owner"])
        fh.write(f"# File placement plan (scripts/propose_splits.py): {n} of {total} asm/_Unknown game functions placed\n")
        fh.write("# why: class = class name, constants = uses that file's constants, callers = only called from that\n")
        fh.write("# file, july17 = July 17 prototype alignment (--july17), psp = PSP twin source file (--psp), between = lies between functions of that file\n\n")
        for g in gaps:
            if not any(f["owner"] for f in g["funcs"]):
                continue
            fh.write(f"gap between {g['left']} and {g['right']}:\n")
            for f in g["funcs"]:
                fh.write(f"    0x{f['addr']:08X} {f['name']:<60} {f['owner'] or '-'}  {f.get('why', '')}\n")
                if f["owner"]:
                    placed[f["owner"]] += 1
            fh.write("\n")
    return placed


# ---------------------------------------------------------------- applying

def apply(lines, segs, game, gaps):
    first, last = game[0]["line"], game[-1]["line"]
    indent = game[0]["indent"]
    new = []          # (start offset, kind, name, tail)
    prepend = defaultdict(list)   # unit -> [func names] to add at the top
    append = defaultdict(list)    # unit -> [func names] to add at the bottom
    new_files = defaultdict(list)
    absorbed = set()
    gap_iter = iter(gaps)
    g = None
    real = [s for s in game if s["real"]]
    # walk segments in order; between real units, emit the gap's pieces
    gaps_by_left = {}
    for gg in gaps:
        gaps_by_left.setdefault(gg["left"], []).append(gg)
    done_gaps = set()

    def emit_gap(gg, gap_start):
        fs = gg["funcs"]
        pieces = []
        for f in fs:
            u = f["owner"]
            if u == gg["left"] and u is not None and not pieces:
                append[u].append(f)
                if f["seg"]["kind"] == "cpp":
                    absorbed.add(f["seg"]["name"])
                continue
            if pieces and pieces[-1][0] == u and u is not None:
                pieces[-1][1].append(f)
            elif u is None and pieces and pieces[-1][0] is None and (
                    f["seg"]["kind"] == "asm" or f["seg"] is pieces[-1][1][-1]["seg"]):
                pieces[-1][1].append(f)
            else:
                pieces.append([u, [f]])
        out = []
        for k, (u, pfs) in enumerate(pieces):
            start = pfs[0]["addr"] - DELTA
            if u is None:
                # keep _Unknown stubs as their own segments, everything else as asm
                f0 = pfs[0]
                if f0["seg"]["kind"] == "cpp":
                    out.append((start, "cpp", f0["seg"]["name"], f0["seg"]["tail"]))
                    rest = [f for f in pfs[1:] if f["seg"] is not f0["seg"]]
                    if rest:
                        out.append((rest[0]["addr"] - DELTA, "asm", "", ""))
                else:
                    out.append((start, "asm", "", ""))
            elif u == gg["right"] and k == len(pieces) - 1:
                prepend[u].extend(pfs)
                out.append((start, "RIGHT", u, ""))
            else:
                new_files[u].extend(pfs)
                out.append((start, "cpp", u, ""))
            for f in pfs:
                if u and f["seg"]["kind"] == "cpp":
                    absorbed.add(f["seg"]["name"])
        if out and not prepend.get(gg["right"]) and out[0][0] != gap_start and not append.get(gg["left"]):
            pass
        return out

    i = 0
    region = []
    for s in game:
        region.append(s)
    k = 0
    while k < len(region):
        s = region[k]
        if s["real"]:
            new.append([s["start"], "cpp", s["name"], s["tail"]])
            k += 1
            continue
        # a gap starts here: collect until next real unit
        j = k
        while j < len(region) and not region[j]["real"]:
            j += 1
        gap_start = s["start"]
        gg = next((x for x in gaps if x["funcs"] and region[k]["start"] <= x["funcs"][0]["addr"] - DELTA < (region[j]["start"] if j < len(region) else GAME_END)), None)
        if gg is None:
            for x in region[k:j]:
                new.append([x["start"], x["kind"], x["name"], x["tail"]])
            k = j
            continue
        pieces = emit_gap(gg, gap_start)
        # the first piece of a gap starts at the gap's original start (covers any padding before it)
        if pieces and not append.get(gg["left"]):
            pieces[0] = (gap_start,) + pieces[0][1:]
        elif pieces and append.get(gg["left"]):
            pass
        for p in pieces:
            if p[1] == "RIGHT":
                # the unit to the right now starts here
                new.append([p[0], "cpp", p[2], next(x["tail"] for x in region[j:j + 1])])
                region[j] = dict(region[j], skip=True)
            else:
                new.append(list(p))
        k = j
        if k < len(region) and region[k].get("skip"):
            k += 1
    for unit in new_files:
        p = os.path.join(ROOT, "src", unit + ".cpp")
        old = open(p, encoding="utf-8").read() if os.path.exists(p) else ""
        if "INCLUDE_ASM" in old or "SKIP_ASM" in old:
            sys.exit(f"{p} already has code; nothing was changed")
    seg_lines = []
    for start, kind, name, tail in new:
        if kind == "asm":
            seg_lines.append(f"{indent}- [0x{start:x}, asm]")
        else:
            seg_lines.append(f"{indent}- [0x{start:x}, cpp, {name}]{tail}")
    out_lines = lines[:first] + seg_lines + lines[last + 1:]
    open(YAML, "w", encoding="utf-8", newline="\n").write("\n".join(out_lines))

    extra_includes = defaultdict(list)

    def stub_body(unit, f):
        """A stub's real C++ (a method body) moves with it, together with the headers it included."""
        if f["seg"]["kind"] != "cpp":
            return ""
        src = open(os.path.join(ROOT, "src", f["seg"]["name"] + ".cpp"), encoding="utf-8").read()
        # the SKIP_ASM block right after the INCLUDE_ASM line (an earlier one may only guard #includes)
        m = re.search(r"INCLUDE_ASM(?:_FILE)?\([^\n]*\);\s*\n#ifdef SKIP_ASM\n(.*?)#endif", src, re.S)
        if not m:
            return ""
        # keep method bodies, and empty placeholder functions (an 8-byte `jr ra` stub that already
        # matches under its func_ name)
        for inc in re.findall(r'^#include [<"][^>"]+[>"]', src, re.M):
            if inc != '#include "common.h"' and inc not in extra_includes[unit]:
                extra_includes[unit].append(inc)
        return "#ifdef SKIP_ASM\n" + m.group(1) + "#endif\n"

    def lines_for(unit, fs):
        return "".join(f'INCLUDE_ASM("{unit}", {f["name"]});\n{stub_body(unit, f)}\n' for f in fs)

    def add_includes(unit, s):
        missing = [inc for inc in extra_includes.get(unit, []) if inc not in s]
        if not missing:
            return s
        anchor = '#include "common.h"\n'
        i = s.find(anchor)
        i = i + len(anchor) if i >= 0 else 0
        return s[:i] + "".join(inc + "\n" for inc in missing) + s[i:]

    for unit, fs in new_files.items():
        p = os.path.join(ROOT, "src", unit + ".cpp")
        os.makedirs(os.path.dirname(p), exist_ok=True)
        body = lines_for(unit, fs)
        s = add_includes(unit, '#include "common.h"\n\n' + body)
        open(p, "w", encoding="utf-8", newline="\n").write(s)
    for unit, fs in append.items():
        p = os.path.join(ROOT, "src", unit + ".cpp")
        s = open(p, encoding="utf-8").read().rstrip("\n") + "\n\n" + lines_for(unit, fs)
        open(p, "w", encoding="utf-8", newline="\n").write(add_includes(unit, s))
    for unit, fs in prepend.items():
        p = os.path.join(ROOT, "src", unit + ".cpp")
        s = open(p, encoding="utf-8").read()
        m = re.search(r"^INCLUDE_ASM", s, re.M)
        s = s[:m.start()] + lines_for(unit, fs) + s[m.start():]
        open(p, "w", encoding="utf-8", newline="\n").write(add_includes(unit, s))
    for unit in absorbed:
        p = os.path.join(ROOT, "src", unit + ".cpp")
        if os.path.exists(p):
            os.remove(p)
    return new_files, append, prepend, absorbed


def main():
    lines, segs, game, gaps = plan()
    if "--only" in sys.argv:
        only = set(sys.argv[sys.argv.index("--only") + 1].split(","))
        for g in gaps:
            for f in g["funcs"]:
                if f["owner"] is not None and f["owner"] not in only:
                    f["owner"], f["why"] = None, ""
    if "--why" in sys.argv:        # keep only the placements made on this evidence (e.g. psp)
        keep = set(sys.argv[sys.argv.index("--why") + 1].split(","))
        for g in gaps:
            for f in g["funcs"]:
                if f["owner"] is not None and f.get("why") not in keep:
                    f["owner"], f["why"] = None, ""
    placed = report(gaps)
    print(f"placed {sum(placed.values())} functions in {len(placed)} files -> {OUT}")
    if "--apply" in sys.argv:
        new_files, app, pre, absorbed = apply(lines, segs, game, gaps)
        print(f"new files {len(new_files)}, grown at the end {len(app)}, grown at the start {len(pre)}, "
              f"_Unknown stubs absorbed {len(absorbed)}")


if __name__ == "__main__":
    main()
