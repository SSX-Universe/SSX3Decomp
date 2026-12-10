#include "common.h"

INCLUDE_ASM("_Unknown/func_0015C8F0", func_0015C8F0);

INCLUDE_ASM("_Unknown/func_0015C8F0", func_0015C910);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ and $D$ stubs for the static initialiser of _Unknown/func_0015B028. It is the same translation
// unit: GCC emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x15BB00), then the
// stubs. Until that unit and its inline copies are one file, this unit compiles the initialiser's source so the stubs
// can be compared (config/static_inits.txt names the symbols).
#include "_Unknown/func_0015B028.cpp"
#endif
