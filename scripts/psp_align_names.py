#!/usr/bin/env python3
"""Name unnamed PS2 functions from the PSP debug map by method order.

Within a source file the PS2 build keeps the PSP build's function order. So when two named PS2 functions
(anchors) are separated by k unnamed functions, and the same two functions are separated by exactly k
functions in the PSP map, those k PSP functions are taken as the names, in order, provided each one's
PS2 size is plausible for its PSP size (the PSP build is unoptimised, so its code is larger).

PSP names are demangled (cMenu::drawBox(const tRect &, bool)); they're turned back into GCC 2.95 mangled
names (drawBox__5cMenuRC5tRectb). Names that can't be mangled (templates, function pointers) end a run.

    python3 scripts/psp_align_names.py --check     how many existing PS2 names the mangler reproduces
    python3 scripts/psp_align_names.py             write docs/psp_align_names.txt and a names file
    python3 scripts/psp_align_names.py --apply     also rename them (scripts/rename_symbol.py --file)
"""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAP = os.path.join(ROOT, "disc_psp", "USRDIR", "old", "ssxd_dvd.map")
SYMS = os.path.join(ROOT, "config", "symbol_addrs.txt")
OUT = os.path.join(ROOT, "docs", "psp_align_names.txt")
NAMES = "/tmp/psp_align_names.list"
PSP_TEXT_END = 0x0040994C   # end of the all_in_one objects; inline (linkonce) code follows

BUILTIN = {
    "void": "v", "bool": "b", "char": "c", "signed char": "Sc", "unsigned char": "Uc", "short": "s",
    "short int": "s", "unsigned short": "Us", "short unsigned int": "Us", "unsigned short int": "Us",
    "int": "i", "unsigned int": "Ui", "unsigned": "Ui", "long": "l", "long int": "l", "unsigned long": "Ul",
    "long unsigned int": "Ul", "unsigned long int": "Ul", "long long": "x", "long long int": "x",
    "unsigned long long": "Ux", "long long unsigned int": "Ux", "float": "f", "double": "d", "wchar_t": "w",
}
OPERATORS = {
    "=": "as", "==": "eq", "!=": "ne", "<": "lt", ">": "gt", "<=": "le", ">=": "ge", "+": "pl", "-": "mi",
    "*": "ml", "/": "dv", "%": "md", "+=": "apl", "-=": "ami", "*=": "aml", "/=": "adv", "[]": "vc",
    "()": "cl", "new": "nw", "delete": "dl", "new []": "vn", "delete []": "vd", "!": "nt", "&&": "aa",
    "||": "oo", "&": "ad", "|": "or", "^": "er", "<<": "ls", ">>": "rs", "++": "pp", "--": "mm", "->": "rf",
}


class Unsupported(Exception):
    pass


def split_top(s, sep=","):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "(<[":
            depth += 1
        elif ch in ")>]":
            depth -= 1
        if ch == sep and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return [x.strip() for x in out]


def ps2_class(name):
    """PSP platform classes (cPSPGraphicsMan, cPSPLensFxMan, ...) are cPS2... in the PS2 build (style_guide.md)."""
    return name.replace("PSP", "PS2")


def mangle_name(qual):
    parts = [ps2_class(p) for p in qual.split("::")]
    for p in parts:
        if not re.match(r"[A-Za-z_]\w*$", p):
            raise Unsupported(qual)
    if len(parts) == 1:
        return f"{len(parts[0])}{parts[0]}"
    q = "".join(f"{len(p)}{p}" for p in parts)
    return (f"Q{len(parts)}" if len(parts) < 10 else f"Q_{len(parts)}_") + q


ENUMS = set()      # filled from the PSP DWARF: enum names (passed by value without the 'G' prefix)


def load_enums():
    sys.path.insert(0, os.path.join(ROOT, "scripts"))
    import psp_class
    d = psp_class.Dwarf(psp_class.DEFAULT_PRX)
    for name, offs in d.index.items():
        if all(d.entry(o)["tag"] == 0x04 for o in offs):
            ENUMS.add(name)


def mangle_type(t, top=True):
    t = t.strip()
    if "(" in t or "<" in t or "[" in t:
        raise Unsupported(t)
    if t.endswith("&"):
        return "R" + mangle_type(t[:-1], False)
    if t.endswith("*"):
        return "P" + mangle_type(t[:-1], False)
    if t.endswith(" const"):
        return mangle_type(t[:-6], top) if top else "C" + mangle_type(t[:-6], False)
    if t.startswith("const "):
        return mangle_type(t[6:], top) if top else "C" + mangle_type(t[6:], False)
    if t.startswith("volatile "):
        return "V" + mangle_type(t[9:], False)
    if t in BUILTIN:
        return BUILTIN[t]
    # a class passed by value is marked with G; an enum isn't
    if top and t.split("::")[-1] not in ENUMS:
        return "G" + mangle_name(t)
    return mangle_name(t)


def mangle_params(params, first_index):
    if params in ([], ["void"]):
        return ""
    types = [mangle_type(p) for p in params]
    out, i, first = "", 0, {}
    while i < len(types):
        t = types[i]
        # EE GCC 2.95 writes repeated builtin types out in full, except bool (checked by compiling:
        # f(bool, bool) -> f__1CbT1, g(int, int, int) -> g__1Ciii)
        simple = t in BUILTIN.values() and t != "b"
        if not simple and t in first:
            k = first[t]
            run = 1
            while i + run < len(types) and types[i + run] == t:
                run += 1
            ks = str(k) if k < 10 else f"_{k}_"
            out += f"T{ks}" if run == 1 else f"N{run}{ks}"
            i += run
            continue
        if not simple:
            first.setdefault(t, i + first_index)
        out += t
        i += 1
    return out


def mangle(demangled):
    """GCC 2.95 mangled name for a demangled C++ function name."""
    m = re.match(r"^(.*?)\((.*)\)( const)?$", demangled.strip())
    if not m:
        raise Unsupported(demangled)
    qual, params, const = m.group(1).strip(), split_top(m.group(2)), bool(m.group(3))
    if "<" in qual:
        raise Unsupported(demangled)
    parts = qual.split("::")
    op = None
    mo = re.match(r"(.*)::operator\s*(.+)$", qual) or re.match(r"()operator\s*(.+)$", qual)
    if mo:
        op = mo.group(2).strip()
        if op not in OPERATORS:
            raise Unsupported(demangled)
        cls = mo.group(1)
        base = f"__{OPERATORS[op]}__"
        if not cls:
            return base + "F" + mangle_params(params, 0)
        return base + ("C" if const else "") + mangle_name(cls) + mangle_params(params, 1)
    if len(parts) == 1:                       # free function
        name = parts[0]
        return f"{name}__F" + (mangle_params(params, 0) or "v")
    cls, name = "::".join(parts[:-1]), parts[-1]
    last_cls = parts[-2]
    if name == last_cls:                      # constructor
        return "__" + mangle_name(cls) + mangle_params(params, 1)
    if name == "~" + last_cls:                # destructor
        return "_$_" + mangle_name(cls)
    return name + "__" + ("C" if const else "") + mangle_name(cls) + mangle_params(params, 1)


# ---------------------------------------------------------------- data

def psp_functions():
    out = []
    for line in open(MAP, encoding="utf-8", errors="replace"):
        m = re.match(r"^([0-9a-f]{8}) ([0-9a-f]{8})\s+0\s{2,}(\S.*?)\s*$", line)
        if m:
            a, size, name = int(m.group(1), 16), int(m.group(2), 16), m.group(3)
            if a < PSP_TEXT_END and "(" in name:
                out.append((a, size, name))
    out.sort()
    return out


def ps2_functions():
    """[(vram, size, name)] for every function splat knows, from the asm files."""
    out = {}
    for dirpath, _, files in os.walk(os.path.join(ROOT, "asm")):
        if "data" in dirpath.split(os.sep):
            continue
        for f in files:
            if not f.endswith(".s"):
                continue
            name = size = None
            for line in open(os.path.join(dirpath, f), encoding="utf-8", errors="replace"):
                m = re.match(r"nonmatching (\S+), 0x([0-9A-Fa-f]+)", line)
                if m:
                    name, size = m.group(1), int(m.group(2), 16)
                    continue
                if name:
                    m2 = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
                    if m2:
                        out[int(m2.group(1), 16)] = (size, name)
                        name = None
    return sorted((a, s, n) for a, (s, n) in out.items())


def main():
    load_enums()
    psp = psp_functions()
    mangled = []
    for a, size, name in psp:
        try:
            mangled.append(mangle(name))
        except Unsupported:
            mangled.append(None)
    index = {}
    for i, mn in enumerate(mangled):
        if mn:
            index.setdefault(mn, []).append(i)

    ps2 = ps2_functions()
    ps2_names = [n for _, _, n in ps2]

    if "--check" in sys.argv:
        cands = [n for n in ps2_names if "__" in n and not n.startswith("func_")]
        hit = [n for n in cands if n in index]
        print(f"PSP functions {len(psp)}, mangled {sum(1 for m in mangled if m)}")
        print(f"PS2 mangled names {len(cands)}, found in the PSP map {len(hit)} ({100 * len(hit) // max(1, len(cands))}%)")
        miss = [n for n in cands if n not in index][:25]
        print("sample not found:", miss)
        return

    used = set(ps2_names)
    proposals = []
    anchors = [(i, index[n][0]) for i, n in enumerate(ps2_names) if n in index and len(index[n]) == 1]
    for (i, p), (j, q) in zip(anchors, anchors[1:]):
        k = j - i - 1
        if k <= 0 or q - p - 1 != k:
            continue
        gap = ps2[i + 1:j]
        if not all(n.startswith("func_") for _, _, n in gap):
            continue
        names = [mangled[x] for x in range(p + 1, q)]
        if any(n is None or n in used for n in names):
            continue
        ok = True
        for (a, s, n), x in zip(gap, range(p + 1, q)):
            ratio = s / max(4, psp[x][1])
            if not 0.08 <= ratio <= 1.3:
                ok = False
        if not ok:
            continue
        for (a, s, n), x in zip(gap, range(p + 1, q)):
            proposals.append((a, n, mangled[x], psp[x][2], s, psp[x][1], ps2_names[i], ps2_names[j]))
            used.add(mangled[x])

    with open(OUT, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(f"# PS2 functions named from the PSP map by order (scripts/psp_align_names.py): {len(proposals)}\n")
        fh.write("# address  old name  ->  new name   (PS2 size / PSP size)   between anchors\n\n")
        for a, old, new, dem, s, ps, l, r in proposals:
            fh.write(f"0x{a:08X} {old} -> {new}   ({s:#x}/{ps:#x})   {dem}   [{l} .. {r}]\n")
    with open(NAMES, "w", encoding="utf-8", newline="\n") as fh:
        for a, old, new, *_ in proposals:
            fh.write(f"0x{a:08X} {new}\n")
    print(f"{len(proposals)} names -> {OUT}")
    if "--apply" in sys.argv and proposals:
        subprocess.run([sys.executable, os.path.join(ROOT, "scripts", "rename_symbol.py"), "--file", NAMES,
                        "--section", "// Named from the PSP map by method order (scripts/psp_align_names.py)"],
                       check=True)


if __name__ == "__main__":
    main()
