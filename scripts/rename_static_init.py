#!/usr/bin/env python3
"""Give a compiled -DSKIP_ASM object's static initialiser the retail names, so objdiff can pair them.

EE GCC 2.95 names a unit's static initialiser `__static_initialization_and_destruction_0` (a local symbol)
and its two stubs `_GLOBAL_$I$<file><random>` / `_GLOBAL_$D$<file><random>`; the random part changes on
every build. Retail's copies are func_XXXXXXXX placeholders. config/static_inits.txt lists, per unit,
the retail names to give them:

    <unit> <initialiser> <$I stub> <$D stub>        e.g.  main/aivisualeffectsmenu func_00250CB0 func_00251690 func_002516B0

A `-` for a stub means it isn't in this unit's retail code: retail has no $D stub when nothing needs
destroying, and an _Unknown unit's $I stub may sit in another _Unknown file until the split. Such a symbol
keeps its random GCC name (objdiff leaves it unpaired).

Usage (from the C++ compile rule, after the strip; obj/current objects only):
    python3 scripts/rename_static_init.py <source .cpp> <object>
Units without an entry are left untouched, so this is a no-op for them.

config/copy_names.txt does the same for a second out-of-line copy of a header inline (a destructor emitted
again by another unit): each line `<unit> <compiled symbol> <retail name>` renames that symbol in the unit's
object, since only one copy can carry the real name in config/symbol_addrs.txt.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, "config", "static_inits.txt")
COPIES = os.path.join(ROOT, "config", "copy_names.txt")
CROSS = "mips-linux-gnu-"


def load_table():
    table = {}
    if not os.path.exists(TABLE):
        return table
    for line in open(TABLE):
        line = line.split("#", 1)[0].split()
        if len(line) == 4:
            table[line[0]] = line[1:]
    return table


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    src, obj = sys.argv[1], sys.argv[2]
    unit = os.path.splitext(os.path.relpath(src, os.path.join(ROOT, "src")))[0].replace(os.sep, "/")
    copies = load_copies().get(unit, [])
    entry = load_table().get(unit)
    if entry is None:
        rename(obj, copies)
        return
    sti, init_stub, fini_stub = entry
    names = subprocess.run([CROSS + "nm", obj], capture_output=True, text=True, check=True).stdout.split("\n")
    renames = []
    kept = 0
    for line in names:
        parts = line.split()
        if len(parts) not in (2, 3):
            continue
        name = parts[-1]
        if name == sti and len(parts) == 2:
            # a link copy that keeps the initialiser as retail asm (scripts/asm_keep.py) already calls it by its
            # retail name (an undefined symbol until the asm is joined in)
            kept += 1
        elif len(parts) != 3:
            continue
        elif name == "__static_initialization_and_destruction_0":
            renames.append((name, sti))
        elif name.startswith("_GLOBAL_$I$"):
            renames.append((name, init_stub))
        elif name.startswith("_GLOBAL_$D$"):
            renames.append((name, fini_stub))
    wanted = [n for n in entry if n != "-"]
    renames = [(old, new) for old, new in renames if new != "-"]
    if len(renames) + kept != len(wanted):
        sys.exit(f"rename_static_init: {unit} is listed in {TABLE} but {obj} has {len(renames)} of the "
                 f"{len(wanted)} symbols")
    rename(obj, renames + copies)


def load_copies():
    copies = {}
    if not os.path.exists(COPIES):
        return copies
    for line in open(COPIES):
        line = line.split("#", 1)[0].split()
        if len(line) == 3:
            copies.setdefault(line[0], []).append((line[1], line[2]))
    return copies


def rename(obj, renames):
    if not renames:
        return
    args = [CROSS + "objcopy"]
    for old, new in renames:
        args += ["--redefine-sym", f"{old}={new}"]
    subprocess.run(args + [obj], check=True)


if __name__ == "__main__":
    main()
