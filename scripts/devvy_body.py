#!/usr/bin/env python3
"""Print the DevvyDont/ssx3 body for one of our functions, as a structural reference to port.

DevvyDont/ssx3 is a near-complete matching decomp of the same executable, written as C-style code
(extern "C", a `self` parameter, raw casts, placeholder names). Its bodies show a statement order and data
layout that compile identically with EE GCC 2.95.3. Port them: rewrite as a member function with this
project's class, member and function names (docs/style_guide.md). Never paste them in as they are.

    python3 scripts/devvy_body.py <our symbol or 0xADDRESS>

Needs a clone of github.com/DevvyDont/ssx3 at $DEVVY_SRC (default: ../devvy-ssx3):
    git clone --depth 1 https://github.com/DevvyDont/ssx3.git ../devvy-ssx3
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEVVY = os.environ.get("DEVVY_SRC", os.path.join(os.path.dirname(ROOT), "devvy-ssx3"))


def symbols(path):
    out = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def skip_asm_block(rest):
    """The lines up to the #endif that closes the SKIP_ASM block, counting nested #if/#ifdef/#ifndef."""
    depth, out = 0, []
    for line in rest.split("\n"):
        directive = line.strip()
        if re.match(r"#\s*if(n?def)?\b", directive):
            depth += 1
        elif re.match(r"#\s*endif\b", directive):
            if depth == 0:
                break
            depth -= 1
        out.append(line)
    return "\n".join(out)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    if not os.path.isdir(os.path.join(DEVVY, "src")):
        sys.exit(f"no DevvyDont clone at {DEVVY}; see the usage text")
    arg = sys.argv[1]
    if arg.lower().startswith("0x"):
        addr = int(arg, 16)
    else:
        addr = symbols(os.path.join(ROOT, "config", "symbol_addrs.txt")).get(arg)
        if addr is None:
            m = re.match(r"func_([0-9A-Fa-f]{8})", arg)
            addr = int(m.group(1), 16) if m else None
    if addr is None:
        sys.exit(f"don't know the address of {arg}")
    theirs = {a: n for n, a in symbols(os.path.join(DEVVY, "config", "symbol_addrs.txt")).items()}
    names = {theirs.get(addr), f"func_{addr:08X}"} - {None}
    for dirpath, _, files in os.walk(os.path.join(DEVVY, "src")):
        for fn in files:
            if not fn.endswith((".c", ".cpp")):
                continue
            path = os.path.join(dirpath, fn)
            text = open(path, encoding="utf-8", errors="replace").read()
            for name in names:
                m = re.search(r'INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[\w$]+,\s*)?' + re.escape(name) + r'(?:__\w*)?\);\s*\n#ifdef SKIP_ASM\n',
                              text)
                if m:
                    body = skip_asm_block(text[m.end():])
                    print(f"// DevvyDont/ssx3 {os.path.relpath(path, DEVVY)}: {name} (0x{addr:08X})")
                    print("// Structural reference only: port it with our names; no extern \"C\", self or raw casts.")
                    print(body)
                    return
    sys.exit(f"no DevvyDont body for 0x{addr:08X} ({', '.join(sorted(names))})")


if __name__ == "__main__":
    main()
