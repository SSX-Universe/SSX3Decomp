#!/bin/bash
# Dumps GCC's RTL passes for one unit, to see why the compiler allocates registers or stack slots the way it
# does (the allocation order and each pseudo's use counts are in the .lreg and .greg dumps).
#   scripts/rtl_dump.sh src/sound/ssxSFX.cpp [dump flags, default "-dl -dg"] [extra cflags, e.g. -G0]
# A .cpp unit compiles as C++ and a .c unit as plain C, like the build's rules. The C library built with SN's
# older compiler (build 1.14, the OLD_CC_RANGES units in configure.py, e.g. lib/spch) needs CC114=1. Per-file
# flags from configure.py's per-file table (such as -G0 or -fno-force-addr) go in the third argument.
# Writes <unit>.s and the pass dumps (<unit>.cc.<pass> or <unit>.c.<pass>) to rtl_dumps/ (git-ignored).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=$ROOT/rtl_dumps
mkdir -p "$OUT"; cd "$ROOT"
case "$1" in
*.c)
    b=$(basename "$1" .c); dumps="$b.c"
    LANG_FLAGS=""
    if [ -n "$CC114" ]; then
        CC=$ROOT/tools/cc/eegcc-2.95.3-V1.14; EXE=$CC/bin/ee-gcc.exe
    else
        CC=$ROOT/tools/cc/eegcc-2.95.3-V1.36-vecmark; EXE=$CC/bin/ee-gcc2953.exe
    fi ;;
*)
    b=$(basename "$1" .cpp); dumps="$b.cc"
    LANG_FLAGS="-xc++ -fno-exceptions -fno-rtti -fforce-addr"
    CC=$ROOT/tools/cc/eegcc-2.95.3-V1.36-vecmark; EXE=$CC/bin/ee-gcc2953.exe ;;
esac
WINEPREFIX=${WINEPREFIX:-$HOME/.wine-pool/$(basename "$ROOT")} WINEDEBUG=${WINEDEBUG:--all} wine "$EXE" $LANG_FLAGS \
    -Iinclude -Isrc -isystem include/sdk/ee -isystem include/gcc -B$CC/lib/gcc-lib/ee/2.95.3/ -O2 -DVERSION_US \
    -DSKIP_ASM $3 "$1" -S ${2:--dl -dg} -o "$OUT/$b.s"
mv "$ROOT/$dumps".* "$OUT/" 2>/dev/null || true
ls "$OUT" | grep "^$b\."
