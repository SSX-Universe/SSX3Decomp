#!/usr/bin/env python3
"""Write docs/accuracy_report.md: how close the decompilation is to the original source, compared with
DevvyDont's SSX 3 decomp.

    python3 scripts/accuracy_report.py [--devvy PATH] [--devvy-report JSON]    (default PATH: ~/devvy-ssx3)

--devvy-report takes an `objdiff-cli report generate -f json` report from a dual build of DevvyDont's tree
(`./configure.py -c -o && ninja` there). With it, the report uses that rebuilt match count instead of their
README graph and breaks their matching functions down by name, as it does for this repo's.

Run it after `python3 configure.py -c -o && ninja` and `scripts/matching_report.py` (it reads MATCHING.md
for the match counts). Everything else comes from config/symbol_addrs.txt, config/ssx3_us.yaml and src/ of
both repositories, so the report can be regenerated at any time. The numbers measure:

- matching: functions whose C/C++ compiles to the retail instructions;
- names: how many function and data symbols carry a real name rather than an invented placeholder;
- file splits: how many translation units have a name backed by evidence rather than a placeholder;
- code style: markers of code that matches without being the original source (fake matches, raw offsets,
  inline asm, extern "C" around C++ code, unnamed fields).
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "docs", "accuracy_report.md")
TEXT_START, TEXT_END = 0x00100000, 0x0042E020

ENTRY = re.compile(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)")
MANGLED = re.compile(r"__(C?)(Q\d|\d+[A-Za-z_]|F|t\d)")      # GCC 2.95 member/function mangling
PLACEHOLDER_FUNC = re.compile(r"^(func_|lbl_|sub_|FUN_)[0-9A-Fa-f]{6,8}")
# Class_method names with no signature: cRider_update, tEventFlags_clear1, luno_cLunoVM_execute
PSEUDO_METHOD = re.compile(r"^(?:[a-z]+_)?[ct][A-Z][A-Za-z0-9]*_\w+$")
# The same invented name given a C signature, e.g. cRider_isPipeJump__FPv: a free function on a void* self.
# It mangles, but the original symbol was the member (isPipeJump__6cRider), so it isn't a real name either.
PSEUDO_WRAPPER = re.compile(r"^(?:[a-z]+_)?[ct][A-Z][A-Za-z0-9]*_\w+?__F")
DTOR = re.compile(r"^_\$_\d+[A-Za-z_]")                     # GCC 2.95 destructor, e.g. _$_6cRider
PLACEHOLDER_DATA = re.compile(r"^(D_|lbl_|jtbl_|dat_|DAT_|unk_)[0-9A-Fa-f]{6,8}")


def symbols(paths):
    funcs, data = {}, {}
    for p in paths:
        if not os.path.exists(p):
            continue
        for line in open(p, encoding="utf-8", errors="replace"):
            m = ENTRY.match(line)
            if not m:
                continue
            name, addr, rest = m.group(1), int(m.group(2), 16), m.group(3)
            if "type:func" in rest:
                funcs[addr] = name
            elif addr >= TEXT_END and "type:label" not in rest and not name.startswith(("lbl_", "jtbl_", ".L")):
                data[addr] = name           # data sections only: entries in .text are labels or untyped code
    return funcs, data


def classify_func(name):
    if PLACEHOLDER_FUNC.match(name):
        return "placeholder"
    if PSEUDO_WRAPPER.match(name):
        return "pseudo"
    if DTOR.match(name) or MANGLED.search(name):
        return "mangled"
    if PSEUDO_METHOD.match(name):
        return "pseudo"
    return "plain"      # C functions and library symbols (MEM_copy, strlen, ...)


def splits(yaml_path):
    """[(start, kind, name, comment)] for the main code segment's subsegments."""
    out = []
    for line in open(yaml_path, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*- \[0x([0-9a-fA-F]+),\s*(\w+)(?:,\s*([^\]]+))?\]\s*(#.*)?", line)
        if m:
            out.append((int(m.group(1), 16), m.group(2), (m.group(3) or "").strip(), m.group(4) or ""))
    return out


def unit_stats(yaml_path):
    segs = splits(yaml_path)
    code = [s for s in segs if s[1] in ("c", "cpp", "asm", "hasm")]
    code.sort()
    units = [s for s in code if s[1] in ("c", "cpp")]
    placeholder = [s for s in units if s[2].startswith("_Unknown/") or re.search(r"func_[0-9A-Fa-f]{8}", s[2])
                   or "needs to be sorted" in s[3]]
    # bytes of the main .text covered by C/C++ units vs left as plain asm (file offsets; .text starts at 0x1000)
    covered = loose = 0
    for i, s in enumerate(code):
        end = code[i + 1][0] if i + 1 < len(code) else s[0]
        size = max(0, end - s[0])
        if s[0] < 0x1000 or s[0] >= 0x1000 + (TEXT_END - TEXT_START):
            continue
        if s[1] in ("c", "cpp"):
            covered += size
        else:
            loose += size
    return {"units": len(units), "placeholder_units": len(placeholder), "covered": covered, "loose": loose}


def matching_counts(path, total_pattern):
    if not os.path.exists(path):
        return None
    text = open(path, encoding="utf-8", errors="replace").read()
    m = re.search(r"\| Matching \| ([\d,]+) \|", text)
    t = re.search(total_pattern, text)
    p = re.search(r"\| Partial \| ([\d,]+) \|", text)
    if not (m and t):
        return None
    num = lambda s: int(s.replace(",", ""))
    return num(m.group(1)), num(p.group(1)) if p else 0, num(t.group(1))


STYLE_MARKERS = [
    ("FAKEMATCH / fake-match comments", r"FAKEMATCH|fakematch|fake match"),
    ('extern "C" blocks', r'extern\s+"C"'),
    ("asm symbol bindings on declarations (C prototype bound to a mangled name)", r"\)\s*__asm__\s*\(\s*\""),
    ("asm statements (inline asm or symbol bindings)", r"\b(asm|__asm__)\s*(volatile\s*)?\("),
    ("goto statements", r"\bgoto\s+\w+"),
    ("raw offset accesses (*(T*)((char*)p + 0x..))", r"\(\s*(char|u8|unsigned char)\s*\*\s*\)\s*\w+\s*\+\s*0x[0-9A-Fa-f]+"),
    ("Ghidra-style param_N / local_N / unk names", r"\b(param_\d+|local_[0-9a-f]+|unk[0-9A-Fa-f]{2,})\b"),
]


def style_counts(src_dir, decompiled_only):
    """Counts of each marker in the decompiled code (#ifdef SKIP_ASM blocks for this repo)."""
    counts = {label: 0 for label, _ in STYLE_MARKERS}
    files = glob.glob(os.path.join(src_dir, "**", "*.c"), recursive=True) + \
        glob.glob(os.path.join(src_dir, "**", "*.cpp"), recursive=True)
    for f in files:
        text = open(f, encoding="utf-8", errors="replace").read()
        if decompiled_only:
            text = "\n".join(re.findall(r"#ifdef SKIP_ASM\n(.*?)#endif", text, re.S))
        for label, pat in STYLE_MARKERS:
            counts[label] += len(re.findall(pat, text))
    headers = glob.glob(os.path.join(src_dir, "**", "*.h"), recursive=True)
    unknown_fields = sum(len(re.findall(r"\bUnknown[0-9A-Fa-f]+\s*\[", open(h, errors="replace").read()))
                         for h in headers)
    return counts, len(files), unknown_fields


def ours_matched_names(path):
    """Name kinds of this repo's Matching functions, from MATCHING.md's per-function rows (demangled names)."""
    kinds = {"mangled": 0, "plain": 0, "pseudo": 0, "placeholder": 0}
    if not os.path.exists(path):
        return None
    for line in open(path, encoding="utf-8", errors="replace"):
        m = re.match(r"\| `(.+?)` \| Matching \|", line)
        if not m:
            continue
        n = m.group(1)
        if re.search(r"(^|::)(func_|lbl_|sub_)[0-9A-Fa-f]{6,8}", n):
            kinds["placeholder"] += 1
        elif PSEUDO_METHOD.match(n):
            kinds["pseudo"] += 1
        elif "::" in n or "(" in n:
            kinds["mangled"] += 1
        else:
            kinds["plain"] += 1
    return kinds


def devvy_matched(report_path):
    """(matched, total, matched name kinds) from an objdiff-cli JSON report of a DevvyDont dual build."""
    import json
    d = json.load(open(report_path))
    kinds = {"mangled": 0, "plain": 0, "pseudo": 0, "placeholder": 0}
    for u in d.get("units", []):
        for f in u.get("functions", []):
            if f.get("fuzzy_match_percent", 0) >= 100:
                kinds[classify_func(f["name"])] += 1
    m = d["measures"]
    return int(m.get("matched_functions", 0)), int(m.get("total_functions", 0)), len(d.get("units", [])), kinds


def pct(a, b):
    return f"{a / b * 100:.1f}%" if b else "n/a"


def name_table(funcs, data, total_funcs, total_data):
    kinds = {"mangled": 0, "plain": 0, "pseudo": 0, "placeholder": 0}
    for n in funcs.values():
        kinds[classify_func(n)] += 1
    unlisted = max(0, total_funcs - len(funcs))
    named_data = sum(1 for n in data.values() if not PLACEHOLDER_DATA.match(n))
    return kinds, unlisted, named_data


def main():
    devvy = os.path.expanduser("~/devvy-ssx3")
    if "--devvy" in sys.argv:
        devvy = sys.argv[sys.argv.index("--devvy") + 1]

    ours_f, ours_d = symbols([os.path.join(ROOT, "config", "symbol_addrs.txt")])
    dev_f, dev_d = symbols([os.path.join(devvy, "config", n) for n in
                            ("symbol_addrs.txt", "lib_symbol_addrs.txt", "gap_symbol_addrs.txt")])
    ours_m = matching_counts(os.path.join(ROOT, "MATCHING.md"), r"\| \*\*Total\*\* \| \*\*([\d,]+)\*\*")
    dev_m = None
    svg = os.path.join(devvy, "docs", "progress.svg")       # their MATCHING.md is older than their README graph
    if os.path.exists(svg):
        m = re.search(r"([\d,]+) / ([\d,]+) functions", open(svg, errors="replace").read())
        if m:
            dev_m = (int(m.group(1).replace(",", "")), 0, int(m.group(2).replace(",", "")))
    dev_rebuilt = None
    if "--devvy-report" in sys.argv:
        dev_rebuilt = devvy_matched(sys.argv[sys.argv.index("--devvy-report") + 1])
    ours_mk = ours_matched_names(os.path.join(ROOT, "MATCHING.md"))
    ours_total = ours_m[2] if ours_m else len(ours_f)
    dev_total = dev_m[2] if dev_m else len(dev_f)
    ours_k, ours_unlisted, ours_named_data = name_table(ours_f, ours_d, ours_total, 0)
    dev_k, dev_unlisted, dev_named_data = name_table(dev_f, dev_d, dev_total, 0)
    ours_u = unit_stats(os.path.join(ROOT, "config", "ssx3_us.yaml"))
    dev_u = unit_stats(os.path.join(devvy, "config", "ssx3_us.yaml"))
    ours_s, ours_files, ours_unk = style_counts(os.path.join(ROOT, "src"), True)
    dev_s, dev_files, dev_unk = style_counts(os.path.join(devvy, "src"), False)

    real = lambda k: k["mangled"] + k["plain"]
    L = []
    L.append("# Decompilation accuracy report")
    L.append("")
    L.append("How close this decompilation is to EA's original source, and how it compares with DevvyDont's SSX 3")
    L.append("decomp. Generated by `scripts/accuracy_report.py`; rerun it to update the numbers. A matching function")
    L.append("only proves the instructions are the same: names, types, file layout and code shape decide whether")
    L.append("it is also the original source, so this report measures those as well.")
    L.append("")
    L.append("## Summary")
    L.append("")
    L.append("| | This repo | DevvyDont |")
    L.append("|---|---|---|")
    if ours_m and dev_m:
        L.append(f"| Functions matching | {ours_m[0]:,} of {ours_m[2]:,} ({pct(ours_m[0], ours_m[2])}) | "
                 f"{dev_m[0]:,} of {dev_m[2]:,} ({pct(dev_m[0], dev_m[2])}) |")
    L.append(f"| Functions with a real name (mangled C++ or a library/C name) | {real(ours_k):,} ({pct(real(ours_k), ours_total)}) | "
             f"{real(dev_k):,} ({pct(real(dev_k), dev_total)}) |")
    L.append(f"| ...of which a full GCC 2.95 mangled C++ name | {ours_k['mangled']:,} | {dev_k['mangled']:,} |")
    L.append(f"| Invented `Class_method` names (no signature) | {ours_k['pseudo']:,} | {dev_k['pseudo']:,} |")
    L.append(f"| Placeholder function names (`func_`, `lbl_`) or none | {ours_k['placeholder'] + ours_unlisted:,} | "
             f"{dev_k['placeholder'] + dev_unlisted:,} |")
    L.append(f"| Data symbols with a real name | {ours_named_data:,} | {dev_named_data:,} |")
    L.append(f"| C/C++ translation units | {ours_u['units']:,} | {dev_u['units']:,} |")
    L.append(f"| ...with a placeholder name (`_Unknown/`, `func_`, \"needs to be sorted\") | {ours_u['placeholder_units']:,} | "
             f"{dev_u['placeholder_units']:,} |")
    L.append(f"| .text bytes inside C/C++ units | {pct(ours_u['covered'], ours_u['covered'] + ours_u['loose'])} | "
             f"{pct(dev_u['covered'], dev_u['covered'] + dev_u['loose'])} |")
    L.append("")
    if ours_mk and dev_rebuilt:
        dm, dt, du, dk = dev_rebuilt
        om = sum(ours_mk.values())
        dsum = sum(dk.values())
        L.append("## Matching functions by name")
        L.append("")
        L.append("A match proves the instructions; the name decides whether the function is also EA's. This counts only")
        L.append("matching functions: for this repo from MATCHING.md, for DevvyDont from a rebuild of their tree (below).")
        L.append("")
        L.append("| Matching functions | This repo | DevvyDont (rebuilt) |")
        L.append("|---|---|---|")
        L.append(f"| With a real mangled C++ name | {ours_mk['mangled']:,} ({pct(ours_mk['mangled'], om)}) | "
                 f"{dk['mangled']:,} ({pct(dk['mangled'], dsum)}) |")
        L.append(f"| With a C / library name | {ours_mk['plain']:,} ({pct(ours_mk['plain'], om)}) | "
                 f"{dk['plain']:,} ({pct(dk['plain'], dsum)}) |")
        L.append(f"| With an invented `Class_method` name | {ours_mk['pseudo']:,} ({pct(ours_mk['pseudo'], om)}) | "
                 f"{dk['pseudo']:,} ({pct(dk['pseudo'], dsum)}) |")
        L.append(f"| With a placeholder (`func_`) | {ours_mk['placeholder']:,} ({pct(ours_mk['placeholder'], om)}) | "
                 f"{dk['placeholder']:,} ({pct(dk['placeholder'], dsum)}) |")
        L.append(f"| **Matching with a name the original build could have had** | "
                 f"**{ours_mk['mangled'] + ours_mk['plain']:,}** | **{dk['mangled'] + dk['plain']:,}** |")
        L.append("")
        L.append("## Independent check of DevvyDont's match count")
        L.append("")
        L.append(f"Their tree was rebuilt here (`./configure.py -c -o && ninja`, objdiff-cli report) with this repo's")
        L.append(f"SN V1.36 compiler: {dm:,} of {dt:,} functions match ({pct(dm, dt)}) in the {du} units that built.")
        L.append("Their README graph's count is close to that, so the coverage figure is real; what it doesn't show is")
        L.append("the naming and code-style difference above and below. Units that need compilers this repo doesn't")
        L.append("have (Sony ee-gcc 2.9 for their runtime-library units) are left out of the rebuilt count.")
        L.append("")
    L.append("## Names")
    L.append("")
    L.append("A real name is one the original build used: a GCC 2.95 mangled C++ name (class, method and argument")
    L.append("types, taken from the PSP debug build's symbols and DWARF), or a C/library name. `Class_method` names")
    L.append("record a guess at the class and method but no signature, so they can't be the original symbol; the")
    L.append("same names given a C signature (`cRider_isPipeJump__FPv`, a free function on a `void*`) mangle but are")
    L.append("counted as invented too, since the original symbol was the member (`isPipeJump__6cRider`).")
    L.append("Placeholders (`func_XXXXXXXX`) carry no information. Functions with no entry in the symbol file at")
    L.append("all are counted as placeholders.")
    L.append("")
    L.append("| Function names | This repo | DevvyDont |")
    L.append("|---|---|---|")
    for k, label in (("mangled", "Mangled C++"), ("plain", "C / library"), ("pseudo", "`Class_method` (invented)"),
                     ("placeholder", "Placeholder")):
        L.append(f"| {label} | {ours_k[k]:,} | {dev_k[k]:,} |")
    L.append(f"| Not in the symbol file | {ours_unlisted:,} | {dev_unlisted:,} |")
    L.append("")
    L.append("## File splits")
    L.append("")
    L.append("Each C/C++ unit should be one of EA's original source files. This repo names units from the")
    L.append("prototype builds' assert strings and the PSP build's class-to-file table; placeholder units hold")
    L.append("functions whose file isn't known yet. Code outside any unit is still plain asm.")
    L.append("")
    L.append("| | This repo | DevvyDont |")
    L.append("|---|---|---|")
    L.append(f"| C/C++ units | {ours_u['units']:,} | {dev_u['units']:,} |")
    L.append(f"| Placeholder units | {ours_u['placeholder_units']:,} | {dev_u['placeholder_units']:,} |")
    L.append(f"| .text bytes in C/C++ units | {ours_u['covered']:,} | {dev_u['covered']:,} |")
    L.append(f"| .text bytes left as plain asm | {ours_u['loose']:,} | {dev_u['loose']:,} |")
    L.append("")
    L.append("## Code style")
    L.append("")
    L.append("Markers of code that matches without being written the way the original was. This repo is counted")
    L.append("over its decompiled `#ifdef SKIP_ASM` blocks only; DevvyDont's over all of `src/`. `extern \"C\"` is")
    L.append("legitimate around real C libraries (both repos have some), so it only signals a problem in game code.")
    L.append("")
    L.append(f"| Marker | This repo ({ours_files} files) | DevvyDont ({dev_files} files) |")
    L.append("|---|---|---|")
    for label, _ in STYLE_MARKERS:
        L.append(f"| {label} | {ours_s[label]:,} | {dev_s[label]:,} |")
    L.append(f"| `UnknownXX[...]` padding fields in headers | {ours_unk:,} | {dev_unk:,} |")
    L.append("")
    L.append("## Where DevvyDont falls behind")
    L.append("")
    L.append("DevvyDont matches far more functions, so on raw coverage it is ahead. Where it is less accurate to the")
    L.append("original source:")
    L.append("")
    L.append(f"- **Names.** {dev_k['pseudo']:,} functions carry invented `Class_method` names and "
             f"{dev_k['placeholder'] + dev_unlisted:,} have placeholders or no symbol; only {dev_k['mangled']:,} have "
             "a real mangled C++ name. This repo uses mangled names from the PSP build wherever the function exists "
             "there, and keeps `func_` otherwise instead of guessing.")
    L.append(f"- **Fake matches.** {dev_s[STYLE_MARKERS[0][0]]:,} FAKEMATCH markers: functions forced to match with "
             "code the original couldn't have had.")
    L.append(f"- **C-style code.** Most DevvyDont files are C-style: free functions on `void* self` pointers, "
             f"{dev_s[STYLE_MARKERS[1][0]]:,} `extern \"C\"` declarations and "
             f"{dev_s[STYLE_MARKERS[2][0]]:,} C prototypes bound to mangled C++ symbols with `__asm__(\"...\")` "
             f"so that C code can call class methods; {dev_s[STYLE_MARKERS[5][0]]:,} raw offset accesses. "
             "The original was C++ classes; this repo writes those classes with their PSP member names.")
    L.append("- **Compiler.** Both repos now build with the same vec_mark-patched SN V1.36 compiler (see "
             "docs/notes/compiler_versions.md), so this is no longer a difference.")
    L.append("")
    L.append("## Where this repo is behind")
    L.append("")
    L.append(f"- **Coverage.** {ours_m[0] if ours_m else 0:,} matching functions against DevvyDont's "
             f"{dev_m[0] if dev_m else 0:,}; {pct(ours_u['loose'], ours_u['covered'] + ours_u['loose'])} of .text is "
             "still outside any C/C++ unit.")
    L.append(f"- **File splits.** {ours_u['placeholder_units']:,} of {ours_u['units']:,} units are placeholders "
             "(`_Unknown/`) waiting for their real file.")
    L.append(f"- **Placeholders.** {ours_k['placeholder'] + ours_unlisted:,} functions still have `func_` names "
             f"and {ours_unk:,} header fields are `UnknownXX` padding: unknown, but not invented.")
    ghidra = ours_s[STYLE_MARKERS[6][0]]
    if ghidra:
        L.append(f"- **Ghidra-style names.** {ghidra:,} `unkNN`/`param_N`/`local_N` names in decompiled code "
                 "(mostly struct fields in C library units); these should become real or `UnknownXX` names.")
    L.append("")
    L.append("## Caveats")
    L.append("")
    L.append("- Name classification is by pattern: a `Class_method` name typed as a function is counted as invented,")
    L.append("  a name with GCC 2.95 mangling as real. A mangled name can still be wrong (a misread signature).")
    L.append("- DevvyDont's symbol files don't list every function (their split creates many automatically), so their")
    L.append("  \"not in the symbol file\" count is high partly for that reason.")
    L.append("- The style markers are regular expressions; they count occurrences, not functions.")
    L.append("- Data names aren't checked against the PSP build: a non-placeholder data name may still be invented.")
    if dev_rebuilt:
        L.append("- The summary's DevvyDont match count is their README graph; the rebuilt count above leaves out the units")
        L.append("  this repo's compilers can't build, so the two differ slightly.")
    else:
        L.append("- DevvyDont's match count comes from their README graph, which may be newer or older than their tree.")
    L.append("- This repo's matching names come from MATCHING.md, which lists them demangled; a member (`Class::f`) is")
    L.append("  counted as a real mangled name.")
    L.append("")
    open(OUT, "w", encoding="utf-8", newline="\n").write("\n".join(L) + "\n")
    print(f"Wrote {OUT}")


if __name__ == "__main__":
    main()
