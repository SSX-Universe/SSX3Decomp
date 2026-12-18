#!/bin/bash
# The three-version check: NTSC-U clean link, regenerate the PAL configs from it (scripts/pal_port.py --write),
# then PAL v1.00 and v2.00 clean links. Prints the three SHA-1 results. Run after every unit-link round (and any
# change to config/ssx3_us.yaml, config/symbol_addrs.txt or the version guards), then commit config/eu100 and
# config/eu200 if they changed.
#     scripts/pal_check.sh              all three
#     scripts/pal_check.sh --no-ntsc    skip the NTSC clean build (out/ and asm/ are already from this tree)
# Builds use ninja -j3; a wine "Connection reset by peer" failure is retried (up to 3 runs per build).
# Exit status 0 only when all three are byte-identical to retail.
cd "$(dirname "$0")/.." || exit 1
. venv/bin/activate
export WINEDEBUG=-all
mkdir -p build
log=build/pal_check.log
: >"$log"

declare -A WANT=(
    [us]=77114dfd1205eaccf1ccc18c5f9650097fa78bd8
    [eu100]=5cdfcd1c0265f438b8f89f7551fdfa718ea84525
    [eu200]=fa2abfc5acbf3a10094901f0908b5e64e2960485
)
declare -A OUT=([us]=out/SLUS_207.72 [eu100]=build/eu100/out/SLES_516.97 [eu200]=build/eu200/out/SLES_516.97)
declare -A RESULT

# ninja with retries: wine's wineserver connection drops now and then under load.
build() {
    local tries run=build/pal_check.run.log
    for tries in 1 2 3; do
        ninja -j3 "$@" >"$run" 2>&1
        local status=$?
        cat "$run" >>"$log"
        [ $status -eq 0 ] && return 0
        grep -q "Connection reset by peer" "$run" || break
        echo "  wine connection reset, rerunning ninja ($tries)" | tee -a "$log"
    done
    grep -A12 "^FAILED" "$run" | head -40
    return 1
}

check() {
    local v=$1 sha
    if [ -f "${OUT[$v]}" ]; then
        sha=$(sha1sum "${OUT[$v]}" | cut -d' ' -f1)
    else
        sha=missing
    fi
    if [ "$sha" = "${WANT[$v]}" ]; then
        RESULT[$v]="IDENTICAL $sha"
    else
        RESULT[$v]="DIFFERENT $sha (want ${WANT[$v]})"
    fi
    echo "$v: ${RESULT[$v]}"
}

if [ "$1" != "--no-ntsc" ]; then
    echo "NTSC-U: clean configure + build"
    rm -f "${OUT[us]}"
    python3 configure.py -c >>"$log" 2>&1 && build
fi
check us
case "${RESULT[us]}" in IDENTICAL*) ;; *) echo "NTSC-U doesn't match: not porting to PAL (log: $log)"; exit 1 ;; esac

for v in eu100 eu200; do
    echo "$v: pal_port.py --write, clean configure + build"
    rm -f "${OUT[$v]}"
    python3 scripts/pal_port.py $v --write >>"$log" 2>&1 \
        && python3 configure.py -c --version $v >>"$log" 2>&1 \
        && build -f build/$v/build.ninja
    check $v
done

echo
for v in us eu100 eu200; do
    echo "$v: ${RESULT[$v]}"
done
git status --short config/eu100 config/eu200
for v in us eu100 eu200; do
    case "${RESULT[$v]}" in IDENTICAL*) ;; *) echo "log: $log"; exit 1 ;; esac
done
exit 0
