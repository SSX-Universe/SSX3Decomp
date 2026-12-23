#!/usr/bin/env python3
"""List what the C/C++ build (the -DSKIP_ASM objects in obj/current) uses but doesn't define.

The matching link takes every unowned data piece from the retail executable, so a variable that is only
declared `extern` in C++ still links there. A build made only from the C/C++ sources (for example a native
port) has no such pieces. This check says what such a build would lack:

  undefined  a symbol a C/C++ object references that no C/C++ object defines, and that isn't supplied by
             prebuilt code (Sony SDK, libc, libgcc, EA hand-written assembly: the asm code objects) or
             listed in config/undefined_data_ignore.txt (linker-script symbols and the like)
  duplicate  a global symbol defined in more than one C/C++ object (not COMMON, not .gnu.linkonce)

Each undefined name carries its retail section: .rodata/.data/.sdata/.lit4 (initialised data), .bss/.sbss
(zero at start), .text (code) or not-in-retail (no retail address: usually a virtual function the C++ declares
but retail never emitted). --data keeps only the variables. The *_stubs.cpp units that #include their parent
unit (only for objdiff) are skipped.

Run after `python3 configure.py -a && ninja` (or -o). Prints nothing and exits 0 when the build is complete.
  --summary   counts only
  --by-unit   group undefined symbols by the first unit that uses them
"""
import argparse
import fnmatch
import os
import re
import subprocess
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NM = "mips-linux-gnu-nm"
IGNORE = os.path.join(ROOT, "config", "undefined_data_ignore.txt")


def objects():
    """(object, kind, source) for every obj/current object: kind 'c' (compiled C/C++), 'lib' (asm code), 'data'."""
    out, phony = {}, set()
    rx = re.compile(r"^build (obj/current/\S+\.o): (\S+) (\S+)")
    with open(os.path.join(ROOT, "build.ninja")) as f:
        for line in f:
            m = rx.match(line)
            if not m:
                continue
            obj, rule, src = m.groups()
            if rule == "phony":
                phony.add(obj)
                continue
            if rule == "as":
                kind = "data" if src.startswith("asm/data/") else "lib"
            else:
                kind = "c"
            out[obj] = (kind, src)
    return out


def includes_parent(src):
    """A *_stubs.cpp unit that #includes another .cpp (its parent unity unit). fe/all_in_one_fe2_stubs and
    util/all_in_one_util_stubs are real units with code and data of their own."""
    if not src.endswith("_stubs.cpp"):
        return False
    with open(os.path.join(ROOT, src)) as f:
        return re.search(r'^#include "[^"]+\.cpp"', f.read(), re.M) is not None


def nm(path):
    """(defined globals, undefined) for one object; defined maps name -> section kind letter."""
    r = subprocess.run([NM, "-P", "--no-sort", path], capture_output=True, text=True, cwd=ROOT)
    defined, undef = {}, set()
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) < 2:
            continue
        name, t = parts[0], parts[1]
        if t == "U":
            undef.add(name)
        elif t in "TDBRSGVWC" or t in ("u", "c"):  # c: a small common (.scommon)
            defined[name] = t
    return defined, undef


def linkonce(path):
    """Names defined in .gnu.linkonce sections (merged by any linker, not duplicates)."""
    names = set()
    r = subprocess.run(["mips-linux-gnu-objdump", "-t", path], capture_output=True, text=True, cwd=ROOT)
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 5 and parts[-3].startswith(".gnu.linkonce"):
            names.add(parts[-1])
        elif len(parts) >= 4 and any(p.startswith(".gnu.linkonce") for p in parts):
            names.add(parts[-1])
    return names


def retail_sections():
    """[(start, end, name)] of the retail executable's allocated sections (linkonce text folded into .text)."""
    r = subprocess.run(["mips-linux-gnu-readelf", "-SW", os.path.join(ROOT, "disc", "SLUS_207.72")],
                       capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-f]{8})\s+[0-9a-f]+\s+([0-9a-f]+)", line)
        if m and int(m.group(2), 16):
            name = ".text" if m.group(1).startswith(".gnu.linkonce.t") else m.group(1)
            out.append((int(m.group(2), 16), int(m.group(2), 16) + int(m.group(3), 16), name))
    return out


def addresses():
    """name -> retail address, from symbol_addrs.txt and the linked executable's symbol table."""
    addr = {}
    elf = os.path.join(ROOT, "out", "SLUS_207.72.elf")
    if os.path.exists(elf):
        r = subprocess.run(["mips-linux-gnu-objdump", "-t", elf], capture_output=True, text=True)
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) >= 5 and re.match(r"^[0-9a-f]{8}$", p[0]):
                addr[p[-1]] = int(p[0], 16)
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt")):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);", line)
        if m:
            addr.setdefault(m.group(1), int(m.group(2), 16))
    return addr


def classify(names):
    """name -> retail section (.text, .rodata, .sdata, .sbss, .bss, ...) or 'not-in-retail'."""
    secs, addr = retail_sections(), addresses()
    out = {}
    for n in names:
        a = addr.get(n)
        out[n] = next((s for lo, hi, s in secs if a is not None and lo <= a < hi), "not-in-retail")
    return out


def load_ignore():
    pats = []
    if os.path.exists(IGNORE):
        for line in open(IGNORE):
            line = line.split("#", 1)[0].strip()
            if line:
                pats.append(line)
    return pats


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--by-unit", action="store_true")
    ap.add_argument("--data", action="store_true", help="only variables (leave out code and not-in-retail names)")
    ap.add_argument("--known", metavar="FILE",
                    help="names in FILE (one per line, # comments) are expected: exit 0 unless something else shows up")
    a = ap.parse_args()

    objs = objects()
    missing = [o for o in objs if not os.path.exists(os.path.join(ROOT, o))]
    if missing:
        print(f"{len(missing)} objects not built (run configure.py -a && ninja first), e.g. {missing[0]}",
              file=sys.stderr)
        return 2

    c_def = defaultdict(list)      # name -> [objects]
    c_undef = defaultdict(set)     # name -> {sources}
    lib_def = set()
    once = set()
    for obj, (kind, src) in objs.items():
        if kind == "data" or (kind == "c" and includes_parent(src)):
            # *_stubs.cpp units that #include their parent unit's source do so only so objdiff can compare the
            # static initialiser's $I/$D stubs; a build from source compiles the parent, not these copies.
            continue
        d, u = nm(obj)
        if kind == "lib":
            lib_def.update(d)
            continue
        once |= linkonce(obj)
        for n, t in d.items():
            c_def[n].append((obj, t))
        for n in u:
            c_undef[n].add(src)

    pats = load_ignore()
    known = set()
    if a.known:
        for line in open(os.path.join(ROOT, a.known) if not os.path.isabs(a.known) else a.known):
            line = line.split("#", 1)[0].strip()
            if line:
                known.add(line)
    ignored = lambda n: any(fnmatch.fnmatchcase(n, p) for p in pats)

    undefined = sorted(n for n in c_undef if n not in c_def and n not in lib_def and not ignored(n))
    duplicate = sorted(n for n, objs_ in c_def.items()
                       if len([t for _, t in objs_ if t not in "CVWuc"]) > 1 and n not in once and not ignored(n))

    kind = classify(undefined)
    if a.data:
        undefined = [n for n in undefined if kind[n] not in (".text", ".vutext", "not-in-retail")]
    if a.summary:
        counts = defaultdict(int)
        for n in undefined:
            counts[kind[n]] += 1
        print(f"undefined {len(undefined)}  duplicate {len(duplicate)}")
        for k in sorted(counts, key=lambda k: -counts[k]):
            print(f"  {k:14} {counts[k]}")
    elif a.by_unit:
        by = defaultdict(list)
        for n in undefined:
            by[sorted(c_undef[n])[0]].append(n)
        for src in sorted(by):
            print(f"{src} ({len(by[src])})")
            for n in by[src]:
                print(f"  {n} [{kind[n]}]")
        for n in duplicate:
            print(f"duplicate {n}: {' '.join(o for o, _ in c_def[n])}")
    else:
        for n in undefined:
            print(f"undefined {n} [{kind[n]}]: {' '.join(sorted(c_undef[n]))}")
        for n in duplicate:
            print(f"duplicate {n}: {' '.join(o for o, _ in c_def[n])}")
    if a.known:
        new = [n for n in undefined + duplicate if n not in known]
        if new:
            print(f"new undefined or duplicate names (not in {a.known}): {' '.join(new)}")
        return 1 if new else 0
    return 1 if undefined or duplicate else 0


if __name__ == "__main__":
    sys.exit(main())
