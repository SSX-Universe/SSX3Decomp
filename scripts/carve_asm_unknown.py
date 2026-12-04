#!/usr/bin/env python3
"""Turn the game functions still in `asm` segments into one-function `_Unknown/` units, so the task server
offers them. Library code (outside propose_splits' GAME_START..GAME_END) is left alone.

    python3 scripts/carve_asm_unknown.py            report what would be carved
    python3 scripts/carve_asm_unknown.py --apply    edit config/ssx3_us.yaml and write src/_Unknown/*.cpp
    python3 scripts/carve_asm_unknown.py --lib [--apply]
                                                    the same for the EA library segments in LIB_SEGMENTS, into
                                                    src/_UnknownLib/: .c units (C code), or .cpp when the
                                                    symbol is C++-mangled (RCMP, SNDPLATFORM_..__Fi)

Run `python3 configure.py -c` first (it reads asm/<offset>.s), then regenerate and run verify_build.sh.
Later, propose_splits.py moves these stubs into real files once names give it the evidence.
"""
import os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import propose_splits as ps

ROOT = ps.ROOT
YAML = os.path.join(ROOT, "config", "ssx3_us.yaml")
SRC = os.path.join(ROOT, "src", "_Unknown")
LIB_SRC = os.path.join(ROOT, "src", "_UnknownLib")

# EA library code still in asm segments (file offsets), carved with --lib. Sony SDK (sce*, libmpeg/ipu, the
# unnamed segments between sce/ units), libc, libm and libgcc stay asm.
LIB_SEGMENTS = {
    0x2AEDC0,  # RCMP movie library (C++)
    0x2B21F0,  # before shape/cmn
    0x2B5740,  # unpackz/unpack (shape)
    0x2B6478,  # SNDSYS_*
    0x2C3440,  # SNDPKTPLAY_*
    0x2C8AB0,  # SNDPLATFORM_*
    0x2D26D0, 0x2D26F0,  # between SND and USTR
    0x2D4018,  # USTR_*
    0x2DF4D0, 0x2DF670,  # FILESYS_*
    0x2E6290,  # THREAD_*
    0x2E7428,  # MEM_fill/MEM_copy, NetGameLink (DirtySock)
    0x2E86A8,  # _SecsToTime (DirtySock)
    0x2EEF50,  # DispList (DirtySock)
    0x2F0088, 0x2F0C68,  # DirtySock platform/time, tag users
    0x2F4B18,  # NetConn (DirtySock)
    0x2F6478, 0x2F6910,  # ProtoAries (DirtySock)
    0x2FC300,  # llSFIO tail, Checksum, CryptXOR, TagFile (Burnout 3 symbols)
    0x32E320, 0x32F0B8, 0x32F0C8, 0x32F310, 0x32F320,  # RCMP / PS2_SONY_CODEC_INTERNAL (C++)
}


# Whole segments of C++ library code: every function there is .cpp, named or not.
CPP_SEGMENTS = {0x2AEDC0, 0x32E320, 0x32F0B8, 0x32F0C8, 0x32F310, 0x32F320}


def is_mangled(sym):
    return sym.startswith(("_$_", "__")) or re.search(r"__(F|C?\d|Q\d|t\d)", sym) is not None


def unit_name(sym, addr):
    """Class_method for a mangled member function, otherwise the symbol itself."""
    if sym.startswith("func_"):
        return sym.split("__")[0]
    m = re.match(r"(_\$_|__|[A-Za-z_]\w*?__)C?(\d+)([A-Za-z_]\w*)", sym)
    if m:
        n = int(m.group(2))
        cls = m.group(3)[:n]
        meth = {"_$_": "dtor", "__": "ctor"}.get(m.group(1), m.group(1)[:-2])
        if len(cls) == n and meth:
            return f"{cls}_{meth}"
    clean = re.sub(r"\W", "_", sym.split("__")[0])
    return clean if clean and len(clean) <= 60 else "func_%08X" % addr


def main():
    apply = "--apply" in sys.argv
    lib = "--lib" in sys.argv
    src_dir, folder = (LIB_SRC, "_UnknownLib") if lib else (SRC, "_Unknown")
    os.makedirs(src_dir, exist_ok=True)
    lines = open(YAML).read().split("\n")
    # objdiff objects are named by basename, so a new unit can't share one with any existing unit
    used = {os.path.splitext(f)[0] for d in (SRC, LIB_SRC) if os.path.isdir(d) for f in os.listdir(d)}
    used |= {m.group(1).rsplit("/", 1)[-1] for m in re.finditer(r", c(?:pp)?, ([^\]\s]+)\]", "\n".join(lines))}
    used = {u.lower() for u in used}
    out, carved, files = [], 0, {}
    for line in lines:
        m = re.match(r"(\s*)- \[(0x[0-9a-fA-F]+), asm\]\s*$", line)
        if not m:
            out.append(line)
            continue
        start = int(m.group(2), 16)
        path = os.path.join(ROOT, "asm", "%X.s" % start)
        wanted = start in LIB_SEGMENTS if lib else ps.GAME_START <= start < ps.GAME_END
        if not wanted or not os.path.exists(path):
            out.append(line)
            continue
        funcs = ps.parse_functions(path)
        if not funcs:
            out.append(line)
            continue
        indent = m.group(1)
        if funcs[0][0] - ps.DELTA != start:   # leading non-function bytes stay asm
            out.append(line)
        # A function that branches to a label defined in the function before it can't be its own unit:
        # the pair stays one asm segment.
        joined = [False] * len(funcs)
        for k in range(1, len(funcs)):
            text = funcs[k][2]
            used_l = set(re.findall(r"\.L[0-9A-F]+", text))
            defined = set(re.findall(r"^\s*(?:jlabel\s+)?(\.L[0-9A-F]+):?\s*$", text, re.M))
            joined[k] = bool(used_l - defined)
        for k, (addr, sym, _) in enumerate(funcs):
            if joined[k]:
                continue
            if k + 1 < len(funcs) and joined[k + 1]:
                out.append(f"{indent}- [0x{addr - ps.DELTA:x}, asm]  # {sym} + {funcs[k + 1][1]}: the second "
                           "branches into the first")
                continue
            if len(sym) > 200:   # too long for its asm/nonmatchings file name: stays asm
                out.append(f"{indent}- [0x{addr - ps.DELTA:x}, asm]")
                continue
            base = unit_name(sym, addr)
            name = base if base.lower() not in used else "%s_%08X" % (base, addr)
            used.add(name.lower())
            kind = "cpp" if (not lib or start in CPP_SEGMENTS or is_mangled(sym)) else "c"
            out.append(f"{indent}- [0x{addr - ps.DELTA:x}, {kind}, {folder}/{name}]  # needs to be sorted")
            files[name] = (sym, kind)
            carved += 1
    nc = sum(1 for _, k in files.values() if k == "c")
    print(f"{carved} functions -> {len(files)} {folder} units ({nc} .c, {len(files) - nc} .cpp)")
    if not apply:
        return
    open(YAML, "w").write("\n".join(out))
    for name, (sym, kind) in files.items():
        with open(os.path.join(src_dir, f"{name}.{kind}"), "w") as fh:
            fh.write(f'#include "common.h"\n\nINCLUDE_ASM("{folder}/{name}", {sym});\n')


if __name__ == "__main__":
    main()
