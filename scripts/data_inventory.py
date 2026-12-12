#!/usr/bin/env python3
"""Inventory of the initialised game data (.data, .rodata, .sdata): every label, what it is, who owns it, and
whether its C/C++ definition exists yet.

Classes:
  lib      data only the prebuilt Sony SDK / libc / libgcc code uses, DWARF frames, newlib data (never game C++)
  literal  data the compiler makes from function bodies: string constants, jump tables, GCC 2.95 pointer-to-member
           constants ({0, -1, pfn}), vtables and type info, and other unnamed data nothing stores to and only one unit's code reads, up to
           16 bytes in .data/.rodata, or any size when one function alone reads it (a local array's initialiser or a
           function-local static: both come back with the function). Larger unnamed blocks that several functions
           read are file-level tables. Literals come back by
           themselves when the functions are compiled, so they are not data work.
  variable everything else: a real global, file static or class static (named or not).

A variable is defined when the C/C++ build (SKIP_ASM) sees a definition of it: its
owner's source defines it outside any #ifndef SKIP_ASM block (a C/C++ data piece alone isn't enough: INCLUDE_RODATA
asm and asm-only blocks sit in C/C++ objects too). Definitions written only for the asm-linked build
(#ifndef SKIP_ASM) don't count: they are not source.

    python3 scripts/data_inventory.py            summary
    python3 scripts/data_inventory.py --list     one line per variable still without a definition
    python3 scripts/data_inventory.py --all      one line per label
Needs a linked build (out/SLUS_207.72.elf and .map) and asm/ from configure.py.
"""
import re, subprocess, sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
import matching_report as mr  # noqa: E402

DELTA = 0xFF000
GP = 0x004A30F0
STORES = {"sb", "sh", "sw", "sd", "sq", "swc1", "sdc1", "swl", "swr", "sdl", "sdr", "usw", "ush", "usd"}
UNNAMED = re.compile(r"(?:D|jtbl)_[0-9A-F]{8}$|[$.]L")


# toolchain libc tables the game reads through macros (isdigit and the rest read _ctype_): libc data, not the game's
LIBC_DATA = {"_ctype_"}
# initialisers of function-local arrays the heuristics can't tell from a shared table (each copied onto the stack by
# its functions: compiler output that comes with them)
# Labels inside a larger variable (code reads a field through its own address): defined when the variable is.
INTERIOR = {
    "gEventSearch": "gVoxEvents", "gEventChoice": "gVoxEvents",  # gVoxEvents.voices[0].sound and .data
    "gPlayChosen": "gVoxInGame",  # gVoxInGame[0].value
    "D_0044FF9C": "gCallbacks", "D_0044FFA0": "gCallbacks", "D_0044FFB0": "gSPCH_ExtVecs",  # [3], [4]; [2]
    # the UnkState block at gChosenKey (spchpriv.h): entries[0] and entries[0].c, records[0].w4 and .data
    "gNumSampleRequests": "gChosenKey", "gSampleRequests": "gChosenKey", "gPlayInfo": "gChosenKey", "gSentenceChoice": "gChosenKey",
}
LOCAL_INITIALISERS = {"D_004973B0"}  # sharedfileio's punctuation[33] in SFIOStringToShiftJIS / SFIOShiftJISToString
# function-local statics: GetScriptSectionMode's sModes (wscript/wscriptfunc), cFELoadHintState::onCreateScreen's
# hintIndex (fe/feloadhintstate.h)
LOCAL_INITIALISERS |= {"D_00445E40", "gLoadHintIndex"}
# the pooled "" string literal (the zero bytes the code passes as an empty string)
EMPTY_STRINGS = {"D_004A1408", "D_004A29E8", "D_004A35A8", "D_004A4A90", "D_0048DCD4"}


TEXT_LO, TEXT_HI = 0x100000, 0x43CE00


def vtable_shaped(raw):
    """A GCC 2.95 vtable that has no _vt$ name yet: a first entry with no function (for a secondary vtable, a class
    with several bases, only the base's offset), then {short delta, short index, function} entries whose functions are
    code addresses (a pure virtual slot points at __pure_virtual). The vtable ends at the first entry with no code
    address; anything after it in the label (padding, the next unlabelled object) is left as it is."""
    raw = raw + b"\0" * (-len(raw) % 8)
    if len(raw) < 16 or any(raw[2:8]):
        return False
    fns = 0
    for i in range(8, len(raw), 8):
        head = int.from_bytes(raw[i:i + 4], "little")
        fn = int.from_bytes(raw[i + 4:i + 8], "little")
        if not (TEXT_LO <= fn < TEXT_HI) or head >> 16:
            break  # pointer-to-member arrays have index -1 in the high halfword; vtable entries 0
        fns += 1
    return fns >= 1

def sections():
    return [(s + DELTA, s + n + DELTA, name) for (s, n), name in zip(mr.DATA_FIGURE_SECTIONS, (".data", ".rodata", ".sdata"))]


def elf_labels(secs):
    out = subprocess.run(["mips-linux-gnu-nm", "-n", str(ROOT / "out" / "SLUS_207.72.elf")], capture_output=True, text=True).stdout
    labs = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) != 3:
            continue
        a = int(p[0], 16)
        if any(lo <= a < hi for lo, hi, _ in secs) and not p[2].startswith((".", "$L", "__gnu_compiled", "gcc2_compiled")):
            labs.setdefault(a, p[2])  # first name at an address
    return labs


def map_owners():
    """address ranges -> input object, from the linker map's .data/.rodata/.sdata input sections."""
    rngs = []
    for line in (ROOT / "out" / "SLUS_207.72.map").read_text(errors="ignore").splitlines():
        m = re.match(r"\s*\.(?:s?data|rodata)\S*\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)", line)
        if m and int(m.group(2), 16):
            rngs.append((int(m.group(1), 16), int(m.group(1), 16) + int(m.group(2), 16), m.group(3)))
    rngs.sort()
    return rngs


def owner_of(obj):
    """('cpp' | 'asm' | 'none', unit) for a map input object path."""
    o = obj.replace("\\", "/")
    m = re.search(r"obj/src/(.+)\.c(?:pp)?\.o$", o) or re.search(r"/src/(.+)\.c(?:pp)?\.o$", o)
    if m:
        return "cpp", m.group(1)
    m = re.search(r"asm/data/(.+)\.(?:s?data|rodata)\.s\.o$", o)
    if m:
        u = m.group(1)
        return ("none", "") if re.fullmatch(r"[0-9A-F]+", u) else ("asm", u)
    return "other", o


def cxx_name(sym):
    """GCC 2.95 static member symbol -> C++ spelling (best effort); plain names unchanged."""
    m = re.match(r"_(\d+)(\w+?)\$(\w+)$", sym)
    if m and len(m.group(2)) == int(m.group(1)):
        return f"{m.group(2)}::{m.group(3)}"
    m = re.match(r"_Q(\d)((?:\d+\w+?)+)\$(\w+)$", sym)
    if m:
        parts, s = [], m.group(2)
        while s:
            n = re.match(r"(\d+)", s)
            k = int(n.group(1))
            parts.append(s[len(n.group(1)):len(n.group(1)) + k])
            s = s[len(n.group(1)) + k:]
        return "::".join(parts) + "::" + m.group(3)
    return sym


def defined_names():
    """Names defined (not extern) at file scope where the SKIP_ASM build sees them, per source file."""
    defs = defaultdict(set)
    decl = re.compile(r"^(?!extern\b|typedef\b|#|//|\s)[^;(){}=]*?\b([A-Za-z_][\w:]*)\s*(?:\[[^\]]*\]\s*)*(?:=|;)")
    # function pointers and arrays of them: void (*name[64])(void) = ...;
    fnptr = re.compile(r"^(?!extern\b|typedef\b|#|//|\s)[^;{}=]*?\(\s*\*\s*([A-Za-z_][\w:]*)\s*(?:\[[^\]]*\]\s*)*\)\s*\([^;{}]*\)\s*(?:=|;)")
    for f in list((ROOT / "src").rglob("*.cpp")) + list((ROOT / "src").rglob("*.c")):
        stack = []  # True where this nesting hides the code from the SKIP_ASM build
        unit = str(f.relative_to(ROOT / "src")).rsplit(".", 1)[0]
        text = f.read_text(errors="ignore")
        namespaces = re.findall(r"^namespace\s+(\w+)\s*\{", text, re.M)
        for line in text.splitlines():
            s = line.strip()
            if s.startswith("#if"):
                stack.append(bool(re.match(r"#ifndef\s+SKIP_ASM\b", s)) or bool(re.match(r"#if\s+0\b", s)))
                continue
            if s.startswith("#else") and stack:
                stack[-1] = not stack[-1] if re.match(r"#else", s) else stack[-1]
                continue
            if s.startswith("#endif") and stack:
                stack.pop()
                continue
            if any(stack):
                continue
            line = re.sub(r"\s*__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", "", line)
            if re.match(r"extern\s+const\b[^;]*=", line):  # extern const T x[] = {...}: a definition with external linkage
                line = line[len("extern"):].lstrip()
            m = decl.match(line) or fnptr.match(line)
            if m:
                defs[unit].add(m.group(1))
                for ns in namespaces:  # a definition inside namespace Snd { } is Snd::name
                    defs[unit].add(f"{ns}::{m.group(1)}")
    return defs


def inventory():
    secs = sections()
    labs = elf_labels(secs)
    image = (ROOT / "disc" / "SLUS_207.72").read_bytes()
    addrs = sorted(labs)
    rngs = map_owners()
    # label sizes: up to the next label or the end of its input section piece
    piece_end = {}
    import bisect
    starts = [r[0] for r in rngs]
    rows = []
    for k, a in enumerate(addrs):
        i = bisect.bisect_right(starts, a) - 1
        lo, hi, obj = rngs[i] if i >= 0 and rngs[i][0] <= a < rngs[i][1] else (a, a + 4, "?")
        nxt = addrs[k + 1] if k + 1 < len(addrs) else hi
        sec, sec_end = next((n, h) for l, h, n in secs if l <= a < h)
        size = min(nxt, hi, sec_end) - a  # the figure's section range ends a label too
        kind, unit = owner_of(obj)
        rows.append(dict(addr=a, size=size, name=labs[a], sec=sec, kind=kind, unit=unit))
    # references from every function's asm
    by_name = {r["name"]: r for r in rows}
    tok = re.compile(r"[A-Za-z_$.][\w$.]*")
    gprel = re.compile(r"(-?0x[0-9A-Fa-f]+|-?\d+)\(\$gp\)")
    import bisect as _b
    label_addrs = [r["addr"] for r in rows]

    def at(addr):  # the label whose bytes hold addr
        i = _b.bisect_right(label_addrs, addr) - 1
        return rows[i] if i >= 0 and rows[i]["addr"] <= addr < rows[i]["addr"] + max(rows[i]["size"], 1) else None
    for r in rows:
        r.update(units=set(), funcs=set(), stored=False, lib=False)
    asm = ROOT / "asm"
    for f in asm.rglob("*.s"):
        if f.parent == asm / "data" or "data" in f.relative_to(asm).parts[:1]:
            continue
        rel = f.relative_to(asm)
        if f.stem in by_name:  # an INCLUDE_RODATA piece (a data label's own file), not a function
            continue
        lib = rel.parts[0] in ("sce", "libc", "libgcc") or (len(rel.parts) == 1 and rel.name not in mr.EA_ASM_UNITS)
        unit = str(rel.parent.relative_to("nonmatchings")) if rel.parts[0] == "nonmatchings" else ("lib" if lib else str(rel))
        for line in f.read_text(errors="ignore").splitlines():
            if "*/" not in line or "label" in line:
                continue
            body = line.split("*/")[-1]
            hits = [by_name[t] for t in tok.findall(body) if t in by_name]
            g = gprel.search(body)
            if g:
                r = at(GP + int(g.group(1), 16 if "x" in g.group(1) else 10))
                if r:
                    hits.append(r)
            if not hits:
                continue
            op = body.split()[0] if body.split() else ""
            for r in hits:
                if lib:
                    r["lib"] = True
                else:
                    r["units"].add(unit)
                    r["funcs"].add(f.stem)
                if op in STORES:
                    r["stored"] = True
    # data pieces that only prebuilt code uses (matching_report's rules) stay out
    libset = {a for a, s, l, f, k in mr.prebuilt_only_data_bytes(detail=True) if k == "lib"}
    defs = defined_names()
    for r in rows:
        a, n = r["addr"], r["name"]
        raw = image[a - DELTA:a - DELTA + r["size"]]
        unnamed = bool(UNNAMED.match(n))
        string = r["size"] > 0 and b"\0" in raw and all(32 <= c < 127 or c in (9, 10, 13) for c in raw[:raw.index(b"\0")]) and raw.index(b"\0") > 0
        # a pointer-to-member constant {0, -1, function}; the asm can split its last byte into a label of its own
        ptmf = (r["size"] in (7, 8) and raw[:4] == b"\0\0\xff\xff") or (
            r["size"] == 1 and image[a - DELTA - 7:a - DELTA - 3] == b"\0\0\xff\xff")
        compiler = n.startswith(("_vt$", "_vt.", "__ti", "__vt_")) or re.match(r"__tf\w", n) is not None or (bool(UNNAMED.match(n)) and vtable_shaped(raw)) or n in LOCAL_INITIALISERS or n in EMPTY_STRINGS
        if a in libset or n in LIBC_DATA or (r["lib"] and not r["units"] and r["kind"] == "none"):
            cls = "lib"
        elif compiler or unnamed and (n.startswith("jtbl_") or string or ptmf or
                          (not r["stored"] and len(r["units"]) <= 1 and
                           (r["sec"] == ".sdata" or r["size"] <= 16 or len(r["funcs"]) <= 1))):
            cls = "literal"
        else:
            cls = "variable"
        r["cls"] = cls
        owner = r["unit"] if r["kind"] in ("cpp", "asm") else (next(iter(r["units"])) if len(r["units"]) == 1 else "")
        r["owner"] = owner
        cx = cxx_name(n)
        r["defined"] = any(cx in d or n in d for u, d in defs.items() if (not owner or u == owner))
    # Class statics belong to the unit holding most of the class's member functions.
    class_units = defaultdict(lambda: defaultdict(int))
    for f in (ROOT / "asm" / "nonmatchings").rglob("*.s"):
        m = re.search(r"__(?:C)?(\d+)([A-Za-z_]\w*)", f.stem)
        if m and len(m.group(2)) >= int(m.group(1)) and f.parent.name != "inline" and "/inline/" not in str(f):
            class_units[m.group(2)[:int(m.group(1))]][str(f.parent.relative_to(ROOT / "asm" / "nonmatchings"))] += 1
    for r in rows:
        cx = cxx_name(r["name"])
        if r["cls"] == "variable" and "::" in cx and r["kind"] != "cpp":
            cls_ = cx.split("::")[-2]
            if class_units.get(cls_):
                r["owner"] = max(class_units[cls_].items(), key=lambda kv: kv[1])[0]
                r["defined"] = cx in defs.get(r["owner"], ())
    # A piece with no owner yet: a label read by several units belongs to the unit that owns its neighbours (the
    # nearest labels in the same input piece that one unit alone reads, previous one first: a unit's data is
    # contiguous).
    for k, r in enumerate(rows):
        if r["owner"] or r["cls"] == "lib":
            continue
        if len(r["units"]) == 1:
            r["owner"] = next(iter(r["units"]))
        for step in (-1, 1):
            j = k + step
            while 0 <= j < len(rows) and rows[j]["kind"] == r["kind"] == "none" and rows[j]["sec"] == r["sec"]:
                if len(rows[j]["units"]) == 1 and abs(rows[j]["addr"] - r["addr"]) < 0x200:
                    r["owner"] = next(iter(rows[j]["units"]))
                    break
                j += step
            if r["owner"]:
                break
        if r["owner"] and r["cls"] == "variable":
            cx = cxx_name(r["name"])
            r["defined"] = cx in defs.get(r["owner"], ()) or r["name"] in defs.get(r["owner"], ())
    # A variable defined in exactly one unit belongs to that unit, whatever its neighbours suggest.
    where = defaultdict(set)
    for u, d in defs.items():
        for n in d:
            where[n].add(u)
    for r in rows:
        if r["cls"] == "variable" and not r["defined"]:
            units = where.get(cxx_name(r["name"]), set()) | where.get(r["name"], set())
            if len(units) == 1:
                r["owner"], r["defined"] = next(iter(units)), True
    by_name = {r["name"]: r for r in rows}
    for r in rows:
        parent = by_name.get(INTERIOR.get(r["name"], ""))
        if parent:
            r["owner"], r["defined"] = parent["owner"], parent["defined"]
    return rows


def main():
    rows = inventory()
    tot = defaultdict(int)
    for r in rows:
        tot[(r["cls"], r["defined"] if r["cls"] == "variable" else None)] += r["size"]
    var = sum(v for (c, d), v in tot.items() if c == "variable")
    done = tot[("variable", True)]
    print(f"variables {var} bytes, defined {done} ({100 * done / max(var, 1):.2f}%); literals {tot[('literal', None)]}; lib {tot[('lib', None)]}")
    if "--list" in sys.argv or "--all" in sys.argv:
        for r in rows:
            if "--all" in sys.argv or (r["cls"] == "variable" and not r["defined"]):
                print(f"{r['addr']:08X} {r['size']:6d} {r['sec']:7s} {r['cls']:8s} {'def' if r['defined'] else '-':3s} "
                      f"{r['kind']:4s} {r['owner'] or '?':40s} {r['name']}  refs:{','.join(sorted(r['units']))[:80]}")


if __name__ == "__main__":
    main()
