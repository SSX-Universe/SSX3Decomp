#!/usr/bin/env python3
"""Disassemble a function from the SSX On Tour (PSP) debug build, looked up by its demangled name.

The debug build (ssxd_dvd) is compiled without optimisation, so its code follows the original source
statement by statement: the order of assignments, which helper/inline calls were made, chained
conditions, loop shapes. Use it to recover the source order when the optimised PS2 code is scheduled.
Its .text addresses in ssxd_dvd.map are exact (the map's data addresses are shifted, .text is not).

Usage:
    python3 scripts/psp_disasm.py "cMenuSys::init(void)"       exact name as in the map
    python3 scripts/psp_disasm.py --grep "cMenuSys::"           list matching map entries
Options:
    --release   use the optimised release build (ssxa_dvd) instead of the debug build
"""
import os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OLD = os.path.join(ROOT, "disc", "pspdisc", "USRDIR", "old")


def load_map(path):
    funcs = []
    for line in open(path, encoding="latin1"):
        m = re.match(r"^([0-9a-f]{8}) ([0-9a-f]{8})\s+\d+\s{2,}(\S.*?)\s*$", line)
        if m and not m.group(3).startswith((".", "*")) and not re.search(r"\.(o|obj|a)\b", m.group(3)):
            funcs.append((int(m.group(1), 16), int(m.group(2), 16), m.group(3)))
    return funcs


def text_section(path):
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 46)
    secs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    stro = secs[shstrndx][4]
    for s in secs:
        if d[stro + s[0]:d.index(b"\0", stro + s[0])] == b".text":
            return d, s[3], s[4], s[5]
    sys.exit("no .text")


def main():
    args = sys.argv[1:]
    build = "ssxa_dvd" if "--release" in args else "ssxd_dvd"
    args = [a for a in args if a != "--release"]
    if not args:
        sys.exit(__doc__)
    funcs = load_map(os.path.join(OLD, build + ".map"))
    if args[0] == "--grep":
        for a, s, n in sorted(funcs):
            if args[1] in n:
                print(f"{a:08x} {s:6x}  {n}")
        return
    want = args[0]
    hits = [f for f in funcs if f[2] == want] or [f for f in funcs if f[2].startswith(want)]
    if not hits:
        sys.exit(f"'{want}' not in {build}.map (try --grep)")
    d, addr, off, size = text_section(os.path.join(OLD, build + ".prx"))
    names = {a: n for a, s, n in funcs}
    for va, sz, name in hits[:4]:
        if not (addr <= va < addr + size):
            print(f"== {name}: {va:#x} is outside .text")
            continue
        o = va - addr + off
        with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as fh:
            fh.write(d[o:o + sz])
        out = subprocess.run(["mips-linux-gnu-objdump", "-D", "-b", "binary", "-m", "mips:allegrex", "-EL",
                              f"--adjust-vma={va:#x}", fh.name], capture_output=True, text=True).stdout
        os.unlink(fh.name)
        print(f"== {name}  ({va:#x}, {sz:#x} bytes)")
        for line in out.split("<.data>:")[-1].strip("\n").split("\n"):
            m = re.search(r"\bjal\s+0x([0-9a-f]+)", line)
            if m and int(m.group(1), 16) in names:
                line += f"    <{names[int(m.group(1), 16)]}>"
            print(line)
        print()


if __name__ == "__main__":
    main()
