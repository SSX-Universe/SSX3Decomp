#include "common.h"

INCLUDE_ASM("_Unknown/func_00247E20", func_00247E20);

INCLUDE_ASM("_Unknown/func_00247E20", func_00247E40);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ and $D$ stubs for the static initialiser of _Unknown/func_00242EB8. It is the same translation
// unit: GCC emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x243838), then the
// stubs. Until that unit and its inline copies are one file, this unit compiles the initialiser's source so the stubs
// can be compared (config/static_inits.txt names the symbols).
#include "_Unknown/func_00242EB8.cpp"
#endif
