import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).parent.parent
OBJDIFF_CLI = ROOT / "tools" / "objdiff" / "objdiff-cli"
if os.environ.get("OBJDIFF_CLI"):
    OBJDIFF_CLI = Path(os.environ["OBJDIFF_CLI"])
elif sys.platform == "darwin":
    # The committed objdiff-cli is a Linux binary; on macOS use the
    # objdiff-cli-macos-* release asset saved as tools/objdiff/objdiff-cli-macos.
    OBJDIFF_CLI = ROOT / "tools" / "objdiff" / "objdiff-cli-macos"


def generate_report():
    if not (ROOT / "obj" / "target").exists() or not (ROOT / "obj" / "current").exists():
        print("obj/target and obj/current not found.")
        print("Run `./configure.py -c -o && ninja` first (the -o flag builds the")
        print("dual target/current objects objdiff needs to compare).")
        sys.exit(1)

    report_path = ROOT / "objdiff_report.tmp.json"
    result = subprocess.run(
        [str(OBJDIFF_CLI), "report", "generate", "-p", str(ROOT), "-o", str(report_path), "-f", "json"],
        capture_output=True,
        text=True,
    )
    if result.returncode != 0:
        print("objdiff-cli failed:")
        print(result.stdout)
        print(result.stderr)
        sys.exit(1)

    data = json.loads(report_path.read_text())
    report_path.unlink()
    return data


# Initialised data sections of the retail ELF, as file offsets and sizes (readelf -S on disc/SLUS_207.72). The yaml
# lists pieces by file offset; a piece runs to the next entry. .bss and .sbss are NOBITS and the yaml has no pieces for them.
DATA_SECTIONS = [(".data", 0x33DE00, 0x19A0C),
                 (".rodata", 0x357900, 0x44718),
                 (".lit4", 0x39C100, 0x5D58),
                 (".sdata", 0x3A1E80, 0x3D74)]
UNINITIALISED = [(".sbss", 0xFBC), (".bss", 0x98EDC)]


def data_ownership():
    """Initialised data bytes in C++-owned pieces (dotted types: .data, .rodata, .lit4, .sdata) against the asm
    pieces (bare types), per section, from config/ssx3_us.yaml. Returns [(section, owned bytes, total bytes,
    owned pieces, pieces)]; piece sizes are clipped to the section bounds."""
    entries = []
    for line in (ROOT / "config" / "ssx3_us.yaml").read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+)(?:,\s*([\w.]+))?", line)
        if m:
            entries.append((int(m.group(1), 16), m.group(2) or ""))
    entries.sort()
    rows = []
    for name, start, size in DATA_SECTIONS:
        end = start + size
        owned = total = owned_pieces = pieces = 0
        for (off, typ), (nxt, _) in zip(entries, entries[1:] + [(end, "")]):
            if not (start <= off < end):
                continue
            length = min(nxt, end) - off
            pieces += 1
            total += length
            if typ.startswith("."):
                owned += length
                owned_pieces += 1
        rows.append((name, owned, total, owned_pieces, pieces))
    return rows


def print_data_ownership():
    rows = data_ownership()
    sizes = dict((n, sz) for n, _, sz in DATA_SECTIONS)
    print("Data owned by C++ (yaml pieces with a dotted type, initialised sections):")
    for name, owned, total, op, pc in rows:
        note = "" if total == sizes[name] else f"  (pieces cover {total} of the section's {sizes[name]} bytes)"
        print(f"  {name:8} {owned:7} / {total:7} bytes  ({100.0 * owned / total:5.2f}%)  {op} / {pc} pieces{note}")
    owned = sum(r[1] for r in rows)
    total = sum(r[2] for r in rows)
    op = sum(r[3] for r in rows)
    pc = sum(r[4] for r in rows)
    print(f"  {'total':8} {owned:7} / {total:7} bytes  ({100.0 * owned / total:5.2f}%)  {op} / {pc} pieces")
    print(f"  .sbss ({UNINITIALISED[0][1]} bytes) and .bss ({UNINITIALISED[1][1]} bytes) hold no initialised data and the "
          "yaml has no pieces for them, so they are not counted.")
    print("  .lit4 stays 0: its pieces are assigned to units (`lit4, unit`) but the float literals are still built from asm.")
    return {"data_owned": owned, "data_owned_total": total, "data_owned_pct": 100.0 * owned / total}


def main():
    if "--ownership" in sys.argv:
        print_data_ownership()
        return
    data = generate_report()
    m = data["measures"]

    total_functions = int(m.get("total_functions", 0))
    matched_functions = int(m.get("matched_functions", 0))
    total_code = int(m.get("total_code", 0))
    matched_code = int(m.get("matched_code", 0))
    total_data = int(m.get("total_data", 0))
    matched_data = int(m.get("matched_data", 0))

    func_pct = m.get("matched_functions_percent", 0.0)
    code_pct = m.get("matched_code_percent", 0.0)
    data_pct = m.get("matched_data_percent", 0.0)

    print(f"Functions matching:  {matched_functions} / {total_functions}  ({func_pct:.2f}%)")
    print(f"Code bytes matching: {matched_code} / {total_code}  ({code_pct:.2f}%)")
    print(f"Data bytes matching (objdiff, symbol-level): {matched_data} / {total_data}  ({data_pct:.2f}%)")
    ownership = print_data_ownership()

    return {
        "total_functions": total_functions,
        "matched_functions": matched_functions,
        "func_pct": func_pct,
        "total_code": total_code,
        "matched_code": matched_code,
        "code_pct": code_pct,
        "total_data": total_data,
        "matched_data": matched_data,
        "data_pct": data_pct,
        **ownership,
    }


if __name__ == "__main__":
    main()
