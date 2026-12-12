#!/bin/bash
# Dumps GCC's RTL passes for one C++ unit, to see why the compiler allocates registers or stack slots the way it
# does (the allocation order and each pseudo's use counts are in the .lreg and .greg dumps).
#   scripts/rtl_dump.sh src/sound/ssxSFX.cpp [dump flags, default "-dl -dg"] [extra cflags, e.g. -G0]
# Writes <unit>.s and <unit>.cc.<pass> to rtl_dumps/ (git-ignored).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
CC=$ROOT/tools/cc/eegcc-2.95.3-V1.36-vecmark
OUT=$ROOT/rtl_dumps
mkdir -p "$OUT"; cd "$ROOT"
b=$(basename "$1" .cpp)
WINEPREFIX=${WINEPREFIX:-$HOME/.wine-pool/$(basename "$ROOT")} wine $CC/bin/ee-gcc2953.exe -xc++ -Iinclude -Isrc \
    -isystem include/sdk/ee -isystem include/gcc -B$CC/lib/gcc-lib/ee/2.95.3/ -O2 -DVERSION_US -fno-exceptions \
    -fno-rtti -fforce-addr -DSKIP_ASM $3 "$1" -S ${2:--dl -dg} -o "$OUT/$b.s"
mv "$ROOT/$b".cc.* "$OUT/" 2>/dev/null || true
ls "$OUT" | grep "^$b"
