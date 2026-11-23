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
                matched, mp, _ = match_rules.compare(sym, other)
                status = "Matching" if matched else "Partial"
            results.append((u["name"], name, sym.get("demangled_name"), int(sym.get("size") or 0), status, mp))

        if (i + 1) % 40 == 0:
            print(f"...{i + 1}/{len(units)} units diffed", file=sys.stderr)

    if tmp_path.exists():
        tmp_path.unlink()
    return results


def write_markdown(final, snapshot_date):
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
            for name, dem, size, status, mp in sorted(attempted, key=lambda x: -x[4]):
                pct_str = f"{mp:.2f}%" if mp is not None else ""
                display_name = (dem or name).replace("|", "\\|")
                lines.append(f"| `{display_name}` | {status} | {pct_str} | {size} |")
            lines.append("")

    OUTPUT.write_text("\n".join(lines) + "\n")
    print(f"Wrote {OUTPUT} ({total_matching} matching, {total_partial} partial, {total_not_started} not started)")


DATA_START, DATA_END = 0x33DE00, 0x3A5C00  # file offsets of .data, .rodata, .lit4 and .sdata
C_DATA_TYPES = {"c", "cpp", ".data", ".rodata", ".sdata", ".lit4", ".sbss", ".bss"}


def data_progress():
    """(bytes of initialised data owned by C/C++ segments, total initialised data bytes) from the yaml."""
    import re
    entries = []
    for line in (ROOT / "config" / "ssx3_us.yaml").read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+),\s*([\w.]+)", line)
        if m:
            entries.append((int(m.group(1), 16), m.group(2)))
    entries.sort()
    done = 0
    for (off, typ), (next_off, _) in zip(entries, entries[1:] + [(DATA_END, None)]):
        if DATA_START <= off < DATA_END and typ in C_DATA_TYPES:
            done += min(next_off, DATA_END) - off
    return done, DATA_END - DATA_START


def name_progress(final):
    """Functions and data symbols with real names (not func_/D_/jtbl_/lit_ placeholders)."""
    import re
    placeholder_func = re.compile(r"^func_[0-9A-Fa-f]{8}")
    funcs_total = len(final)
    funcs_named = sum(1 for r in final if not placeholder_func.match(r[1]))
    placeholder_data = re.compile(r"^(D|jtbl|lit|literal)_[0-9A-Fa-f]{8}$")
    data_total = data_named = 0
    # data symbols: the shared data files, plus the constants units now own (dlabel in their
    # asm/nonmatchings files: INCLUDE_RODATA files and jump tables migrated into functions)
    paths = sorted((ROOT / "asm" / "data").glob("*.s")) + sorted((ROOT / "asm" / "nonmatchings").rglob("*.s"))
    for path in paths:
        for line in path.read_text(errors="replace").splitlines():
            m = re.match(r"\s*dlabel\s+(\S+)", line) if "nonmatchings" in path.parts else                 re.match(r"\s*(?:glabel|dlabel)\s+(\S+)", line)
            if m:
                data_total += 1
                if not placeholder_data.match(m.group(1)):
                    data_named += 1
    return funcs_named, funcs_total, data_named, data_total


def write_graphic(final, snapshot_date):
    """docs/progress.svg: progress bars for matched code and matched functions."""
    total = len(final)
    matching = sum(1 for r in final if r[4] == "Matching")
    partial = sum(1 for r in final if r[4] == "Partial")
    total_bytes = sum(r[3] for r in final) or 1
    matched_bytes = sum(r[3] for r in final if r[4] == "Matching")
    partial_bytes = sum(r[3] for r in final if r[4] == "Partial")

    data_done, data_total = data_progress()
    funcs_named, funcs_total, vars_named, vars_total = name_progress(final)
    width, bar_x, bar_w = 640, 24, 592

    def bar(y, label, done, part, whole, detail):
        done_w = max(0.0, bar_w * done / whole)
        part_w = max(0.0, bar_w * part / whole)
        pct = done / whole * 100
        return f"""
  <text x="{bar_x}" y="{y}" class="label">{label}</text>
  <text x="{bar_x + bar_w}" y="{y}" class="pct" text-anchor="end">{pct:.2f}%</text>
  <rect x="{bar_x}" y="{y + 10}" width="{bar_w}" height="18" rx="4" class="track"/>
  <rect x="{bar_x}" y="{y + 10}" width="{done_w:.1f}" height="18" rx="4" class="done"/>
  <rect x="{bar_x + done_w:.1f}" y="{y + 10}" width="{part_w:.1f}" height="18" class="partial"/>
  <text x="{bar_x}" y="{y + 46}" class="detail">{detail}</text>"""

    height = 458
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
  </style>
  <rect width="{width}" height="{height}" rx="10" class="bg"/>
  <text x="24" y="34" class="title">SSX 3 decompilation progress</text>
  <text x="24" y="54" class="sub">NTSC-U SLUS_207.72 · matching C++ · updated {snapshot_date}</text>{bar(84, "Total matching", matched_bytes, partial_bytes, total_bytes, f"{matched_bytes:,} of {total_bytes:,} bytes of code matched")}{bar(158, "Functions", matching, partial, total, f"{matching:,} of {total:,} functions matched · {partial:,} partial")}{bar(232, "Data", data_done, 0, data_total, f"{data_done:,} of {data_total:,} bytes of initialised data in C++ (.data, .rodata, .lit4, .sdata)")}{bar(306, "Function names", funcs_named, 0, funcs_total, f"{funcs_named:,} of {funcs_total:,} functions have real names (not func_ placeholders)")}{bar(380, "Variable names", vars_named, 0, vars_total, f"{vars_named:,} of {vars_total:,} data symbols have real names (not D_/jtbl_ placeholders)")}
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
    write_markdown(final, snapshot_date)
    write_graphic(final, snapshot_date)


if __name__ == "__main__":
    main()
