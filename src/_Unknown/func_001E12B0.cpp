#include "common.h"

INCLUDE_ASM("_Unknown/func_001E12B0", func_001E12B0);

INCLUDE_ASM("_Unknown/func_001E12B0", func_001E12D0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ and $D$ stubs for the static initialiser of _Unknown/func_001DBC98. It is the same translation
// unit: GCC emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x1DC900), then the
// stubs. Until that unit and its inline copies are one file, this unit compiles the initialiser's source so the stubs
// can be compared (config/static_inits.txt names the symbols).
#include "_Unknown/func_001DBC98.cpp"
#endif
