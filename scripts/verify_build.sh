#!/bin/bash
# Full link of out/SLUS_207.72 and a byte-for-byte compare with disc/SLUS_207.72, then a rebuild of
# the dual objects (obj/target + obj/current) used by objdiff and scripts/check_func.py.
# Exit status 0 only when the linked executable is identical to retail.
cd "$(dirname "$0")/.." || exit 1
. venv/bin/activate

log=$(mktemp)
python3 configure.py -c >"$log" 2>&1 && ninja >>"$log" 2>&1
build=$?
if [ $build -ne 0 ]; then
    grep -A12 "^FAILED" "$log" | head -40
    echo "FULL BUILD FAILED"
fi

result=1
if [ $build -eq 0 ]; then
    sha1sum disc/SLUS_207.72 out/SLUS_207.72
    if cmp -s disc/SLUS_207.72 out/SLUS_207.72; then
        echo "IDENTICAL"
        result=0
    else
        echo "DIFFERENT: $(cmp -l disc/SLUS_207.72 out/SLUS_207.72 | wc -l) bytes differ"
    fi
fi

python3 configure.py -c -o >"$log" 2>&1 && ninja >>"$log" 2>&1 || { tail -20 "$log"; echo "dual-object rebuild failed"; }
rm -f "$log"
exit $result
