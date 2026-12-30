"""Generates MATCHING.md (per-function match status) and docs/progress.svg (the README graphic).

Requires a dual build first: `./configure.py -c -o && ninja`.

For each unit, diffs obj/target against obj/current and classifies every function as Matching (the
same rules as scripts/check_func.py, see scripts/match_rules.py), Partial (has C++ that doesn't match
yet) or Not Started (still a raw INCLUDE_ASM stub).
"""

import json
import re
import os
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules

ROOT = Path(__file__).parent.parent
OBJDIFF_CLI = ROOT / "tools" / "objdiff" / "objdiff-cli"
if os.environ.get("OBJDIFF_CLI"):
    OBJDIFF_CLI = Path(os.environ["OBJDIFF_CLI"])
elif sys.platform == "darwin":
    # The committed objdiff-cli is a Linux binary; on macOS use the
    # objdiff-cli-macos-* release asset saved as tools/objdiff/objdiff-cli-macos.
    OBJDIFF_CLI = ROOT / "tools" / "objdiff" / "objdiff-cli-macos"
OBJDIFF_JSON = ROOT / "objdiff.json"
OUTPUT = ROOT / "MATCHING.md"
GRAPHIC = ROOT / "docs" / "progress.svg"


def load_units():
    data = json.loads(OBJDIFF_JSON.read_text())
    return data["units"]


def run_report():
    out = ROOT / "objdiff_report.tmp.json"
    result = subprocess.run(
        [str(OBJDIFF_CLI), "report", "generate", "-p", str(ROOT), "-o", str(out), "-f", "json", "-d"],
        capture_output=True,
        text=True,
    )
    if result.returncode != 0:
        print("objdiff-cli report failed:", result.stderr, file=sys.stderr)
        sys.exit(1)
    data = json.loads(out.read_text())
    out.unlink()
    return data


def per_unit_matched_counts(report):
    counts = {}
    for u in report["units"]:
        mf = u["measures"].get("matched_functions", 0)
        if mf:
            counts[u["name"]] = int(mf)
    return counts


def diff_unit(target_path, base_path, tmp_path):
    # With no base, objdiff lists the target's symbols with no match_percent (= Not Started).
    cmd = [str(OBJDIFF_CLI), "diff", "-1", target_path]
    if base_path:
        cmd += ["-2", base_path]
    cmd += ["-o", str(tmp_path), "--format", "json"]
    if tmp_path.exists():
        tmp_path.unlink()
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0 or not tmp_path.exists():
        return None
    try:
        data = json.loads(tmp_path.read_text())
    except Exception:
        return None
    return data


NOT_A_FUNCTION = re.compile(r"^(D_[0-9A-F]{8}|jtbl_[0-9A-F]{8}|lit_|\.?L[0-9A-F]{8}$)")
TEXT_SIZE = 0x0042E020 - 0x00100000      # .text of SLUS_207.72


def check_totals(results):
    """Fail loudly if the report counts more function bytes than the game has code."""
    total = sum(r[3] for r in results)
    if total > TEXT_SIZE:
        sys.exit(f"matching_report: {total:#x} bytes of functions, but .text is only {TEXT_SIZE:#x} bytes; "
                 "data or jump-table labels are being counted as functions")


def collect_functions(units):
    tmp_path = ROOT / "_matching_report_diff.tmp.json"
    results = []  # (unit, name, demangled, size, match_percent)
    for i, u in enumerate(units):
        if u["name"].startswith("data/"):      # data-only splits have no code
            continue
        target_path = u.get("target_path")
        if not target_path or not (ROOT / target_path).exists():
            continue
        # Units with no source file have no base_path. Don't fall back to obj/current:
        # that's the same asm assembled again, so every function would diff as 100%.
        base_path = u.get("base_path")
        if base_path and not (ROOT / base_path).exists():
            continue

        data = diff_unit(target_path, base_path, tmp_path)
        if data is None:
            continue

        right = {s.get("name"): s for s in data.get("right", {}).get("symbols", [])
                 if s.get("kind") == "SYMBOL_FUNCTION"}
        for sym in data.get("left", {}).get("symbols", []):
            if sym.get("kind") != "SYMBOL_FUNCTION":
                continue
            name = sym.get("name")
            if not name or name.endswith(".NON_MATCHING"):
                continue
            # Data and jump-table labels aren't functions even if an older split typed them @function
            # (splat's EEGCC default wrote every label with glabel; see config/ssx3_us.yaml).
            if NOT_A_FUNCTION.match(name):
                continue
            other = right.get(name) if base_path else None
            if other is None:
                status, mp = "Not Started", None
            else:
                matched, mp, _ = match_rules.compare(sym, other, u["name"])
                status = "Matching" if matched else "Partial"
            results.append((u["name"], name, sym.get("demangled_name"), int(sym.get("size") or 0), status, mp))

        if (i + 1) % 40 == 0:
            print(f"...{i + 1}/{len(units)} units diffed", file=sys.stderr)

    if tmp_path.exists():
        tmp_path.unlink()
    return results


def write_markdown(final, snapshot_date, kept=()):
    by_unit = defaultdict(list)
    for unit, name, dem, size, status, mp in final:
        by_unit[unit].append((name, dem, size, status, mp))

    total_matching = sum(1 for r in final if r[4] == "Matching")
    total_partial = sum(1 for r in final if r[4] == "Partial")
    total_not_started = sum(1 for r in final if r[4] == "Not Started")
    total = len(final)

    lines = []
    lines.append("# Function matching report")
    lines.append("")
    lines.append(
        "Auto-generated from [objdiff](tools/objdiff) by diffing every unit's `obj/target` "
        "against `obj/current`. Regenerate with a dual build "
        "(`./configure.py -c -o && ninja`) followed by "
        "`python3 scripts/matching_report.py`; see [CONTRIBUTING.md](CONTRIBUTING.md)."
    )
    lines.append("")
    lines.append(f"Snapshot as of {snapshot_date}.")
    lines.append("")
    lines.append("**Status definitions:**")
    lines.append(
        "- **Matching**: the C++ compiles to the same instructions as retail, by the rules of "
        "`scripts/check_func.py` (it also counts a function whose only differences are the retail "
        "alignment nop after it, or the name of a data symbol that hasn't been split out yet)."
    )
    lines.append(
        "- **Partial**: has C++ under `#ifdef SKIP_ASM`, but it doesn't match yet. The percentage is "
        "objdiff's match score."
    )
    lines.append("- **Not started**: still only an `INCLUDE_ASM` stub.")
    lines.append("")
    lines.append("| | Count | % of total |")
    lines.append("|---|---|---|")
    lines.append(f"| Matching | {total_matching:,} | {total_matching / total * 100:.2f}% |")
    lines.append(f"| Partial | {total_partial:,} | {total_partial / total * 100:.2f}% |")
    lines.append(f"| Not started | {total_not_started:,} | {total_not_started / total * 100:.2f}% |")
    lines.append(f"| **Total** | **{total:,}** | |")
    lines.append("")
    matched_bytes = sum(r[3] for r in final if r[4] == "Matching")
    total_bytes = sum(r[3] for r in final)
    lines.append(f"Code matched: {matched_bytes:,} of {total_bytes:,} bytes ({matched_bytes / total_bytes * 100:.2f}%).")
    lines.append("")
    if kept:
        kept_bytes = sum(r[3] for r in kept)
        lines.append(
            f"Not counted above: {len(kept):,} functions ({kept_bytes:,} bytes) in asm segments with no source "
            "file. They are the Sony SDK libraries, the toolchain's libc and libgcc, and hand-written assembly, "
            "which stay asm (see the roadmap in AGENTS.md).")
        lines.append("")
    lines.append("## Per-file summary")
    lines.append("")
    lines.append(
        "Only files with at least one Matching or Partial function are listed here; "
        "files that are 100% Not Started are omitted from this table (see the full "
        "per-file breakdown further down for every file, including those)."
    )
    lines.append("")
    lines.append("| File | Matching | Partial | Not started | Total |")
    lines.append("|---|---|---|---|---|")

    unit_summary = []
    for unit in sorted(by_unit.keys()):
        items = by_unit[unit]
        m = sum(1 for it in items if it[3] == "Matching")
        p = sum(1 for it in items if it[3] == "Partial")
        n = sum(1 for it in items if it[3] == "Not Started")
        unit_summary.append((unit, m, p, n, len(items)))

    for unit, m, p, n, t in sorted(unit_summary, key=lambda x: (-(x[1] + x[2]), x[0])):
        if m == 0 and p == 0:
            continue
        lines.append(f"| `{unit}` | {m} | {p} | {n} | {t} |")

    lines.append("")
    lines.append("## Full per-file breakdown")
    lines.append("")
    lines.append(
        "Every unit, including ones with no progress yet. Matching and Partial functions "
        "are listed individually with their match percentage; Not Started functions are "
        "only counted (there's nothing to report per-function until an implementation is "
        "attempted)."
    )
    lines.append("")

    for unit, m, p, n, t in sorted(unit_summary, key=lambda x: x[0]):
        lines.append(f"### `{unit}`")
        lines.append("")
        lines.append(f"{m} matching, {p} partial, {n} not started ({t} total)")
        lines.append("")
        items = by_unit[unit]
        attempted = [it for it in items if it[3] in ("Matching", "Partial")]
        if attempted:
            lines.append("| Function | Status | Match % | Size |")
            lines.append("|---|---|---|---|")
            # A Matching function scores 100%: check_func.py compared its instructions. objdiff gives 0.00% to
            # header inlines, whose copies are weak (linkonce) symbols it can't pair with the retail function.
            attempted = [(n, d, sz, st, 100.0 if st == "Matching" else mp) for n, d, sz, st, mp in attempted]
            for name, dem, size, status, mp in sorted(attempted, key=lambda x: -x[4]):
                pct_str = f"{mp:.2f}%" if mp is not None else ""
                display_name = (dem or name).replace("|", "\\|")
                lines.append(f"| `{display_name}` | {status} | {pct_str} | {size} |")
            lines.append("")

    OUTPUT.write_text("\n".join(lines) + "\n")
    print(f"Wrote {OUTPUT} ({total_matching} matching, {total_partial} partial, {total_not_started} not started)")


DATA_START, DATA_END = 0x33DE00, 0x3A5C00  # file offsets of .data, .rodata, .lit4 and .sdata
# The sections the Data figure counts (file offset, size, from the retail ELF's section table). Left out: .lit4
# and .gcc_except_table, which the compiler generates from the functions' code (they come with code matching,
# not as data a source file defines), and the alignment padding between sections, which the linker adds.
DATA_FIGURE_SECTIONS = ((0x33DE00, 0x19A0C),   # .data
                 (0x357900, 0x44718),   # .rodata
                 (0x3A1E80, 0x3D74))    # .sdata
C_DATA_TYPES = {"c", "cpp", ".data", ".rodata", ".sdata", ".lit4", ".sbss", ".bss"}


# newlib's own data (impure.o's struct _reent and _impure_ptr, mallocr.o's bin table __malloc_av_), by address. Only
# libc uses it, but a comment in include/stdio.h names _impure_ptr and a stray word in lobbyman's data looks like a
# pointer into the bins, which the reference scan would take for game uses.
LIBC_DATA = ((0x00454658, 0x004550F0),)
EA_ASM_UNITS = {"2C61E8.s", "2E7574.s"}  # EA's own asm text segments; they become code, so their data counts


def prebuilt_only_data_bytes(detail=False):
    """Bytes of not-yet-split data (asm/data) used only by prebuilt code that stays asm: the Sony SDK, the
    toolchain's libc and libgcc (asm/sce, asm/libc, asm/libgcc and the unnamed asm/<offset>.s text segments, except
    EA's own asm). That data never moves into C/C++, so it is left out of the data progress total.

    A data label counts when nothing outside the prebuilt code refers to it (no game asm, no C/C++ source, no other
    data label except ones that are themselves prebuilt-only) and the prebuilt code reaches it directly or through
    such data."""
    asm_dir = ROOT / "asm"
    tok = re.compile(r"\b([A-Za-z_$.][\w$.]*)\b")
    addr_tok = re.compile(r"(?:D|jtbl)_([0-9A-F]{8})")
    labels, file_end = [], {}
    # Only the unnamed pieces the yaml has now: splat doesn't delete the files of pieces that were renamed, split
    # or moved into C, and a stale file's labels overlap the current ones (that made the total negative).
    current = {f"{int(m.group(1), 16):X}.{m.group(2)}.s" for m in re.finditer(
        r"- \[(0x[0-9A-Fa-f]+), (data|sdata|rodata)\]", (ROOT / "config" / "ssx3_us.yaml").read_text())}
    data_files = [f for f in sorted((asm_dir / "data").glob("*.s")) if f.name in current]
    for f in data_files:
        cur, pending, top = None, False, 0
        for line in f.read_text(errors="ignore").splitlines():
            m = re.match(r"\s*(?:dlabel|glabel)\s+(\S+)", line)
            if m:
                cur, pending = m.group(1), True
                continue
            m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
            if m:
                a = int(m.group(1), 16)
                top = max(top, a)
                if cur and pending:
                    labels.append([a, 0, cur, f])
                    pending = False
        file_end[f] = top + 4
    labels.sort(key=lambda x: x[0])
    for k, lab in enumerate(labels):
        nxt = labels[k + 1][0] if k + 1 < len(labels) and labels[k + 1][3] == lab[3] else file_end[lab[3]]
        lab[1] = nxt - lab[0]
    by_name = {lab[2]: i for i, lab in enumerate(labels)}
    by_addr = {lab[0]: i for i, lab in enumerate(labels)}

    def label_of(t):
        i = by_name.get(t)
        if i is None:
            m = addr_tok.fullmatch(t)
            if m:
                i = by_addr.get(int(m.group(1), 16))
        return i

    def is_prebuilt(path):
        rel = path.relative_to(asm_dir)
        if rel.parts[0] in ("sce", "libc", "libgcc"):
            return True
        return len(rel.parts) == 1 and re.fullmatch(r"[0-9A-F]+\.s", rel.name) is not None and rel.name not in EA_ASM_UNITS

    refs = defaultdict(set)
    for f in asm_dir.rglob("*.s"):
        if f.parent == asm_dir / "data":
            continue
        kind = "lib" if is_prebuilt(f) else "game"
        for line in f.read_text(errors="ignore").splitlines():
            if "label" in line or "*/" not in line:
                continue
            for t in tok.findall(line.split("*/")[-1]):
                i = label_of(t)
                if i is not None:
                    refs[i].add(kind)
    for pattern in ("src/**/*.c", "src/**/*.cpp", "src/**/*.h", "include/**/*.h"):
        for f in ROOT.glob(pattern):
            for t in set(tok.findall(f.read_text(errors="ignore"))):
                i = by_name.get(t)
                if i is not None:
                    refs[i].add("game")
    referrers = defaultdict(set)  # label -> data labels that point at it
    for f in data_files:
        cur = None
        for line in f.read_text(errors="ignore").splitlines():
            m = re.match(r"\s*(?:dlabel|glabel)\s+(\S+)", line)
            if m:
                cur = by_name.get(m.group(1))
                continue
            if cur is None or "*/" not in line:
                continue
            for t in tok.findall(line.split("*/")[-1]):
                j = label_of(t)
                if j is not None and j != cur:
                    referrers[j].add(cur)
    candidates = {i for i in range(len(labels)) if "game" not in refs[i]}
    changed = True
    while changed:
        changed = False
        for j in list(candidates):
            if any(x not in candidates for x in referrers.get(j, ())):
                candidates.discard(j)
                changed = True
    points_to = defaultdict(set)
    for j, srcs in referrers.items():
        for x in srcs:
            points_to[x].add(j)
    lib = {i for i in candidates if "lib" in refs[i]}
    stack = list(lib)
    while stack:
        for j in points_to.get(stack.pop(), ()):
            if j in candidates and j not in lib:
                lib.add(j)
                stack.append(j)
    # Two more kinds of data never become game C/C++: DWARF exception frames (a CIE and its FDEs; EA's path and
    # speech libraries and some SDK objects were built with exceptions, and the compiler emits them with the
    # functions), and unreferenced data inside the prebuilt code's data (version stamps, padding): an unreferenced
    # label whose nearest referenced labels in its piece (one, at the piece's edge) are prebuilt-only counts as prebuilt.
    image = (ROOT / "disc" / "SLUS_207.72").read_bytes() if (ROOT / "disc" / "SLUS_207.72").exists() else b""
    cie = bytes.fromhex("100000000000000001000178")
    for i, lab in enumerate(labels):
        if any(lo <= lab[0] < hi for lo, hi in LIBC_DATA):
            lib.add(i)
    for i, lab in enumerate(labels):
        off = lab[0] - 0xFF000
        if not refs[i] and image[off:off + len(cie)] == cie:
            lib.add(i)
    for i, lab in enumerate(labels):
        if refs[i] or i in lib:
            continue
        prev = next((j for j in range(i - 1, -1, -1) if labels[j][3] == lab[3] and refs[j]), None)
        nxt = next((j for j in range(i + 1, len(labels)) if labels[j][3] == lab[3] and refs[j]), None)
        near = [j for j in (prev, nxt) if j is not None]  # at a piece's edge, the one referenced neighbour decides
        if near and all(j in lib for j in near):
            lib.add(i)
    if detail:  # (address, size, label, file, 'lib' | 'game' | 'none') for every label of the unnamed pieces
        return [(lab[0], lab[1], lab[2], lab[3].name, "lib" if i in lib else ("game" if "game" in refs[i] else "none"))
                for i, lab in enumerate(labels)]
    return sum(labels[i][1] for i in lib)


def data_progress():
    """(bytes of initialised data owned by C/C++ segments, initialised data bytes that will be C/C++) from the yaml.
    Counts .data, .rodata and .sdata (DATA_FIGURE_SECTIONS); the total leaves out the data that only the prebuilt Sony
    SDK, libc and libgcc asm uses."""
    import re
    entries = []
    for line in (ROOT / "config" / "ssx3_us.yaml").read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+),\s*([\w.]+)", line)
        if m:
            entries.append((int(m.group(1), 16), m.group(2)))
    entries.sort()
    done = 0
    for (off, typ), (next_off, _) in zip(entries, entries[1:] + [(DATA_END, None)]):
        if typ not in C_DATA_TYPES:
            continue
        for start, size in DATA_FIGURE_SECTIONS:  # only the part inside a counted section
            done += max(0, min(next_off, start + size) - max(off, start))
    return done, sum(size for _, size in DATA_FIGURE_SECTIONS) - prebuilt_only_data_bytes()

PREBUILT_DIRS = ("sce/", "libc/", "libgcc/")
UNPLACED_DIRS = ("_Unknown/", "_UnknownLib/")


def files_progress():
    """(files used, original, created). Files used = every .c/.cpp unit in the yaml plus every .h under src/,
    leaving out the prebuilt Sony SDK, libc and libgcc units, the unplaced _Unknown/_UnknownLib units (not real
    files yet) and the empty placeholder files. A file is original
    when an original build names it (config/file_evidence.txt: retail, prototype and PSP strings, maps and DWARF),
    compared by file name. A .cpp/.c we created for a header an original build names (or a header for a named
    .cpp/.c) counts as original too; so do inline-copy units (src/inline/<header>_<addr>), by their header."""
    import re
    names = set()
    ev = ROOT / "config" / "file_evidence.txt"
    if ev.exists():
        for line in ev.read_text().splitlines():
            if line and not line.startswith("#"):
                names.add(line.split("\t")[0].rsplit("/", 1)[-1])
    stems = {n.rsplit(".", 1)[0] for n in names}
    used = set()
    for m in re.finditer(r"- \[0x[0-9A-Fa-f]+, (?:c|cpp), ([^\]]+)\]", (ROOT / "config" / "ssx3_us.yaml").read_text()):
        u = m.group(1).strip()
        if u.startswith(PREBUILT_DIRS + UNPLACED_DIRS):
            continue
        for ext in (".cpp", ".c"):
            if (ROOT / "src" / (u + ext)).exists():
                used.add(u + ext)
                break
    for h in (ROOT / "src").rglob("*.h"):
        rel = h.relative_to(ROOT / "src").as_posix()
        if not rel.startswith(PREBUILT_DIRS + UNPLACED_DIRS):
            used.add(rel)
    original = 0
    for f in used:
        try:
            if (ROOT / "src" / f).read_text(errors="ignore").startswith("//Known file in project"):
                continue
        except OSError:
            pass
        base = f.rsplit("/", 1)[-1].lower()
        stem = base.rsplit(".", 1)[0]
        if f.startswith("inline/"):
            stem = re.sub(r"_[0-9A-Fa-f]{6,8}$", "", stem)
        if base in names or stem in stems:
            original += 1
    return len(used), original, len(used) - original


# Data sections of the retail ELF (from its section headers): real variables live in these.
DATA_SECTIONS = [(0x0043CE00, 0x0043CE00 + 0x19A0C),   # .data
                 (0x004A0E80, 0x004A0E80 + 0x3D74),    # .sdata
                 (0x004A4C00, 0x004A4C00 + 0xFBC),     # .sbss
                 (0x004A5C00, 0x004A5C00 + 0x98EDC)]   # .bss
RODATA = (0x00456900, 0x00456900 + 0x44718)
GP = 0x004A30F0


def name_progress(final):
    """Functions with real names, and data objects with real names.

    Data objects: every address in .data/.sdata/.sbss/.bss that the code refers to (a gp-relative offset or a
    %hi/%lo/%gp_rel symbol in asm/), plus the data entries of config/symbol_addrs.txt there, plus the named
    .rodata objects there (vtables, named tables). Literal pools (.lit4), string literals and jump tables
    aren't counted: they never get names. A reference inside an object of known size (size: in
    symbol_addrs.txt) counts as that object. Named = has a non-placeholder name in symbol_addrs.txt, so a
    variable named only in C++ counts once its data entry is added there."""
    import re
    placeholder_func = re.compile(r"^func_[0-9A-Fa-f]{8}")
    # Created (descriptive) names: tagged `descriptive` in symbol_addrs.txt, or naming an unknown class or
    # member (cUnknown..., tUnknown..., UnknownXX). Everything else non-placeholder is an original name.
    descriptive = set()
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text(errors="replace").splitlines():
        m = re.match(r"\s*(\S+)\s*=\s*0x[0-9A-Fa-f]+\s*;(.*)", line)
        if m and re.search(r"\bdescriptive\b", m.group(2)):
            descriptive.add(m.group(1))

    def created(name):
        return name in descriptive or "Unknown" in name

    funcs_total = len(final)
    named_funcs = [r[1] for r in final if not placeholder_func.match(r[1])]
    funcs_named = len(named_funcs)
    funcs_created = sum(1 for n in named_funcs if created(n))
    placeholder = re.compile(r"^(D|jtbl|lit|literal)_[0-9A-Fa-f]{8}$")

    def in_data(a):
        return any(lo <= a < hi for lo, hi in DATA_SECTIONS)

    names, sized = {}, []                       # addr -> name; (start, end, name) for sized objects
    by_name = {}
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text(errors="replace").splitlines():
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)", line)
        if not m or "type:func" in m.group(3):
            continue
        a = int(m.group(2), 16)
        by_name[m.group(1)] = a
        names[a] = m.group(1)
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if sz:
            sized.append((a, a + int(sz.group(1), 16)))

    refs = set()
    sym = re.compile(r"%(?:hi|lo|gp_rel)\(([^)+]+)\)")
    gp_off = re.compile(r"(-?0x[0-9A-Fa-f]+)\(\$gp\)|\$gp, (-?0x[0-9A-Fa-f]+)")
    for path in list((ROOT / "asm").rglob("*.s")):
        if "data" in path.parts and path.parent.name == "data":
            continue                            # the data files themselves (labels, not references)
        text = path.read_text(errors="replace")
        for m in sym.finditer(text):
            n = m.group(1)
            a = int(n[2:], 16) if re.match(r"D_[0-9A-Fa-f]{8}$", n) else by_name.get(n)
            if a is not None:
                refs.add(a)
        for m in gp_off.finditer(text):
            refs.add((GP + int(m.group(1) or m.group(2), 16)) & 0xFFFFFFFF)

    # config/data_extra.txt: header and function-local statics (named there, as their names repeat), and
    # addresses that aren't variables (literals, fields of a named object, SDK/libc-only data).
    not_vars, statics = set(), set()
    extra_path = ROOT / "config" / "data_extra.txt"
    if extra_path.exists():
        for line in extra_path.read_text(errors="replace").splitlines():
            m = re.match(r"0x([0-9A-Fa-f]+)\s+(\w+)(?:\s+(\S+))?(.*)", line)
            if not m:
                continue
            a = int(m.group(1), 16)
            if m.group(2) == "static" and m.group(3):
                if a not in names or placeholder.match(names[a]):
                    names[a] = m.group(3)
                    statics.add(a)
                    if re.search(r"\bdescriptive\b", m.group(4)):
                        descriptive.add(m.group(3))
            else:
                not_vars.add(a)

    objects = set()
    for a in (refs | set(names)) - not_vars:
        if in_data(a):
            owner = next((lo for lo, hi in sized if lo <= a < hi), a)
            objects.add(owner)
        elif RODATA[0] <= a < RODATA[1] and a in names and not placeholder.match(names[a]):
            objects.add(a)                      # named rodata: vtables, tables
    # A header static has one copy per unit that includes the header: count each name once.
    seen = set()
    for a in sorted(objects & statics):
        if names[a] in seen:
            objects.discard(a)
        seen.add(names[a])
    data_total = len(objects)
    named_objs = [names[a] for a in objects if a in names and not placeholder.match(names[a])]
    data_named = len(named_objs)
    data_created = sum(1 for n in named_objs if created(n))
    return funcs_named, funcs_created, funcs_total, data_named, data_created, data_total


def write_graphic(final, snapshot_date):
    """docs/progress.svg: progress bars for matched code and matched functions."""
    total = len(final)
    matching = sum(1 for r in final if r[4] == "Matching")
    partial = sum(1 for r in final if r[4] == "Partial")
    total_bytes = sum(r[3] for r in final) or 1
    matched_bytes = sum(r[3] for r in final if r[4] == "Matching")
    partial_bytes = sum(r[3] for r in final if r[4] == "Partial")

    try:  # real variables with a C/C++ definition, over all real variables (scripts/data_inventory.py)
        import data_inventory
        inv = data_inventory.inventory()
        rows = [r for r in inv if r["cls"] == "variable"]
        vars_done, vars_total = sum(r["size"] for r in rows if r["defined"]), sum(r["size"] for r in rows)
        # Compiler literals (strings, float constants, jump tables, vtables) aren't written as definitions: the
        # compiler emits them with the code that uses them. One counts as done once every function that reads it
        # matches; one only data reads (a vtable, a string in a table) once its owner unit's functions all match.
        matched = {r[1] for r in final if r[4] == "Matching"}
        func_names = {r[1] for r in final}
        unit_done = defaultdict(lambda: True)
        for r in final:
            unit_done[r[0]] &= r[4] == "Matching"
        lits = [r for r in inv if r["cls"] == "literal"]
        lit_total = sum(r["size"] for r in lits)
        # A vtable is compiler output from its class declaration (emitted where the class's #pragma implementation
        # is): it counts once the C++ build emits it with retail's bytes and relocations (scripts/vtable_check.py),
        # whatever the state of the constructors that store it.
        try:
            import vtable_check
            same_vtables = vtable_check.identical_vtables()
        except Exception as e:  # no objdiff objects yet
            print("vtable check unavailable:", e)
            same_vtables = None
        def lit_is_done(r):
            if same_vtables is not None and r["name"].startswith(("_vt$", "_vt.")):
                return r["name"] in same_vtables
            if r.get("defined"):  # a table the C++ defines under its placeholder name (D_0045B058 and the like)
                return True
            readers = r["funcs"] & func_names  # rodata tables that point at it aren't readers
            if readers:
                return readers <= matched
            return bool(r["owner"]) and r["owner"] in unit_done and unit_done[r["owner"]]
        lit_done = sum(r["size"] for r in lits if lit_is_done(r))
        if os.environ.get("DATA_MISSING_OUT"):  # list of what the Data bar still lacks, for reviewing the figure
            with open(os.environ["DATA_MISSING_OUT"], "w") as out:
                for r in inv:
                    if r["cls"] == "variable" and not r["defined"]:
                        why = "variable not defined"
                    elif r["cls"] == "literal" and not lit_is_done(r):
                        rd = sorted(r["funcs"] & func_names)
                        why = ("literal read by " + ",".join(f for f in rd if f not in matched)) if rd else "literal, data-only, owner not fully matched"
                        if same_vtables is not None and r["name"].startswith(("_vt$", "_vt.")):
                            why = "vtable differs from the C++ build's (or isn't emitted)"
                    else:
                        continue
                    out.write(f"{r['addr']:08X}\t{r['size']}\t{r['sec']}\t{r['owner'] or r['unit'] or '?'}\t{r['name']}\t{why}\n")
        data_done, data_total = vars_done + lit_done, vars_total + lit_total
        data_detail = (f"{vars_done:,} of {vars_total:,} bytes of variables defined · {lit_done:,} of {lit_total:,} "
                       f"bytes of literals with their code matched (SDK data left out)")
    except Exception as e:  # no linked build yet
        print("data inventory unavailable:", e)
        data_done, data_total = data_progress()
        data_detail = f"{data_done:,} of {data_total:,} bytes of game data"
    funcs_named, funcs_created, funcs_total, vars_named, vars_created, vars_total = name_progress(final)
    files_total, files_original, files_created = files_progress()
    width, bar_x, bar_w = 640, 24, 592

    def bar(y, label, done, part, whole, detail, part_class="partial", pct_of_both=False):
        done_w = max(0.0, bar_w * done / whole)
        part_w = max(0.0, bar_w * part / whole)
        pct = (done + part if pct_of_both else done) / whole * 100
        return f"""
  <text x="{bar_x}" y="{y}" class="label">{label}</text>
  <text x="{bar_x + bar_w}" y="{y}" class="pct" text-anchor="end">{pct:.2f}%</text>
  <rect x="{bar_x}" y="{y + 10}" width="{bar_w}" height="18" rx="4" class="track"/>
  <rect x="{bar_x}" y="{y + 10}" width="{done_w:.1f}" height="18" rx="4" class="done"/>
  <rect x="{bar_x + done_w:.1f}" y="{y + 10}" width="{part_w:.1f}" height="18" class="{part_class}"/>
  <text x="{bar_x}" y="{y + 42}" class="detail">{detail}</text>"""

    height = 484
    svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">
  <style>
    .bg {{ fill: #0d1117; }}
    .title {{ font: 600 18px sans-serif; fill: #e6edf3; }}
    .sub {{ font: 12px sans-serif; fill: #8b949e; }}
    .label {{ font: 600 14px sans-serif; fill: #e6edf3; }}
    .pct {{ font: 600 14px sans-serif; fill: #3fb950; }}
    .detail {{ font: 12px sans-serif; fill: #8b949e; }}
    .track {{ fill: #21262d; }}
    .done {{ fill: #3fb950; }}
    .partial {{ fill: #d29922; }}
    .created {{ fill: #388bfd; }}
    .rule {{ stroke: #30363d; stroke-width: 1; }}
    .section {{ font: 600 16px sans-serif; fill: #e6edf3; }}
  </style>
  <rect width="{width}" height="{height}" rx="10" class="bg"/>
  <text x="24" y="34" class="title">SSX 3 decompilation progress</text>
  <text x="24" y="54" class="sub">NTSC-U SLUS_207.72 · matching C++ · updated {snapshot_date}</text>{bar(76, "Total matching", matched_bytes, partial_bytes, total_bytes, f"{matched_bytes:,} of {total_bytes:,} bytes of code matched")}{bar(136, "Functions", matching, partial, total, f"{matching:,} of {total:,} functions matched · {partial:,} partial")}{bar(196, "Data", data_done, 0, data_total, data_detail)}
  <line x1="24" y1="254" x2="616" y2="254" class="rule"/>
  <text x="24" y="280" class="section">Accuracy</text>{bar(304, "Function names", funcs_named - funcs_created, funcs_created, funcs_total, f"{funcs_named:,} of {funcs_total:,} functions named · {funcs_named - funcs_created:,} original (green) · {funcs_created:,} created (blue)", "created", True)}{bar(364, "Variable names", vars_named - vars_created, vars_created, vars_total, f"{vars_named:,} of {vars_total:,} variables named · {vars_named - vars_created:,} original (green) · {vars_created:,} created (blue)", "created", True)}{bar(424, "Files", files_original, files_created, files_total, f"{files_total:,} files used · {files_original:,} original (green) · {files_created:,} created (blue)", "created", False)}
</svg>
"""
    GRAPHIC.parent.mkdir(exist_ok=True)
    GRAPHIC.write_text(svg)
    print(f"Wrote {GRAPHIC}")


def main():
    if not (ROOT / "obj" / "target").exists() or not (ROOT / "obj" / "current").exists():
        print("obj/target and obj/current not found.")
        print("Run `./configure.py -c -o && ninja` first (the -o flag builds the")
        print("dual target/current objects objdiff needs to compare).")
        sys.exit(1)

    import datetime

    snapshot_date = datetime.date.today().isoformat()

    units = load_units()
    final = collect_functions(units)
    check_totals(final)
    # Asm segments (units with no source file) are prebuilt library code and hand-written asm that stays
    # asm, so they are reported apart and left out of the progress totals.
    no_source = {u["name"] for u in units if not u.get("base_path")}
    kept = [r for r in final if r[0] in no_source]
    final = [r for r in final if r[0] not in no_source]
    write_markdown(final, snapshot_date, kept)
    write_graphic(final, snapshot_date)
    # For the task server (local, not committed): partial functions stay open for improvement, and only a
    # function that MATCHES closes its task.
    (ROOT / "tools" / "decomp_server" / "partial_symbols.txt").write_text(
        "".join(f"{r[0]} {r[1]}\n" for r in final if r[4] == "Partial"))
    # The functions a unit linked from its C++ keeps as retail asm (configure.py, scripts/asm_keep.py): every
    # Partial one, so a function links its C++ as soon as it matches (after the next configure).
    (ROOT / "config" / "linked_asm_funcs.txt").write_text(
        "# unit function: Partial functions, written by scripts/matching_report.py. A unit in config/linked_cxx.txt\n"
        "# links these from retail's asm (scripts/asm_keep.py, docs/notes/unit_link.md).\n"
        + "".join(f"{r[0]} {r[1]}\n" for r in sorted(final) if r[4] == "Partial"))
    # Functions that match with no C++ under their stub (bodies that live in a header) close their tasks too.
    (ROOT / "tools" / "decomp_server" / "matched_symbols.txt").write_text(
        "".join(f"{r[0]} {r[1]}\n" for r in final if r[4] == "Matching"))


if __name__ == "__main__":
    main()
