#!/usr/bin/env python3
"""Turn Class_method placeholder names into GCC 2.95 mangled names from the PSP debug map.

Many functions carry a C-style placeholder such as cGameLoadScreen_loadTexture: the class and method are
known (mostly from DevvyDont), the signature isn't. When the PSP map has exactly one function
Class::method(...), its signature gives the mangled name (scripts/psp_align_names.py's mangler).

A rename is proposed only when:
  - exactly one way of splitting the placeholder at an underscore names a PSP Class::method, and that
    method has exactly one signature in the PSP map (no overloads);
  - the mangled name isn't already used, and isn't proposed for two addresses;
  - the PS2 function's size is plausible for the PSP one (PSP/PS2 between 0.25 and 16: the PSP build is
    unoptimised and keeps asserts);
  - the function doesn't call another function that is (or would be named) the same Class::method, which
    is how a PS2-only wrapper borrowing its callee's name looks.

    python3 scripts/placeholder_names.py            report, and write the names file
    python3 scripts/placeholder_names.py --apply    also rename (scripts/rename_symbol.py --file)
"""
import glob, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import psp_align_names as pan

ROOT = pan.ROOT
NAMES = "/tmp/placeholder_names.list"
PLACEHOLDER = re.compile(r"^(c[A-Z][A-Za-z0-9_]*)$")


def main():
    pan.load_enums()
    psp = {}                                   # (class, method) -> [(demangled, size)]
    for _addr, size, name in pan.psp_functions():
        m = re.match(r"^(?:.*\s)?([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)\(", name)
        if m:
            psp.setdefault((m.group(1), m.group(2)), []).append((name, size))

    syms, used = [], set()
    for line in open(pan.SYMS, encoding="utf-8"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            used.add(m.group(1))
            if "type:func" in line:
                syms.append((m.group(1), int(m.group(2), 16)))

    size, body = {}, {}
    for path in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", "**", "*.s"), recursive=True):
        text = open(path, encoding="utf-8", errors="replace").read()
        m = re.search(r"nonmatching (\S+), 0x([0-9A-Fa-f]+)", text)
        if m:
            size[m.group(1)] = int(m.group(2), 16)
            body[m.group(1)] = set(re.findall(r"\bjal\s+(\S+)", text))

    proposals, skipped = [], {}
    for name, addr in syms:
        if not PLACEHOLDER.match(name) or "__" in name or name.startswith("func_"):
            continue
        cands = []
        for i, ch in enumerate(name):
            if ch == "_" and 0 < i < len(name) - 1:
                key = (name[:i], name[i + 1:])
                if key in psp:
                    cands.append(key)
        if len(cands) != 1:
            skipped[name] = "no PSP Class::method" if not cands else "ambiguous split"
            continue
        sigs = psp[cands[0]]
        if len(sigs) != 1:
            skipped[name] = f"{len(sigs)} overloads"
            continue
        demangled, psp_size = sigs[0]
        try:
            new = pan.mangle(demangled)
        except pan.Unsupported:
            skipped[name] = "can't mangle"
            continue
        if new in used:
            skipped[name] = f"{new} already used"
            continue
        ps2 = size.get(name)
        if ps2 and not 0.25 <= psp_size / ps2 <= 16:
            skipped[name] = f"size PSP {psp_size:#x} vs PS2 {ps2:#x}"
            continue
        cls, meth = cands[0]
        if any(c == name or c.startswith(f"{meth}__") and f"{len(cls)}{cls}" in c for c in body.get(name, ())
               if c != name) or f"{cls}_{meth}" in {c for c in body.get(name, ()) if c != name}:
            skipped[name] = "calls the same Class::method (wrapper?)"
            continue
        proposals.append((addr, name, new, demangled))

    count = {}
    for _a, _n, new, _d in proposals:
        count[new] = count.get(new, 0) + 1
    final = [p for p in proposals if count[p[2]] == 1]
    for a, n, new, d in final:
        print(f"0x{a:08X}  {n:<45} -> {new}    ({d})")
    reasons = {}
    for r in skipped.values():
        key = r.split(" ")[0] if r[0].isdigit() else r.split(" (")[0]
        reasons[key] = reasons.get(key, 0) + 1
    print(f"\n{len(final)} renames ({len(proposals) - len(final)} dropped as duplicates); skipped {len(skipped)}:",
          ", ".join(f"{k}: {v}" for k, v in sorted(reasons.items(), key=lambda kv: -kv[1])))
    with open(NAMES, "w") as fh:
        for a, _n, new, _d in final:
            fh.write(f"0x{a:08X} {new}\n")
    print(f"names file: {NAMES}")
    if "--apply" in sys.argv and final:
        subprocess.run([sys.executable, os.path.join(ROOT, "scripts", "rename_symbol.py"), "--file", NAMES],
                       cwd=ROOT, check=True)


if __name__ == "__main__":
    main()
