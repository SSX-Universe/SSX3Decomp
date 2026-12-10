#include "common.h"

INCLUDE_ASM("_Unknown/func_002BAEE8", func_002BAEE8);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser of _Unknown/func_002B8818 (the sound code). It is the same
// translation unit: GCC emits the initialiser, then the unit's deferred inline copies (the inline/ units from
// 0x2B9138), then the stub. Until that unit and its inline copies are one file, this unit compiles the
// initialiser's source so the stub can be compared (config/static_inits.txt names the symbols).
#include "_Unknown/func_002B8818.cpp"
#endif
