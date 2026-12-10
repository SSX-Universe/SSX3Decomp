#include "common.h"

INCLUDE_ASM("_Unknown/func_00284B80", func_00284B80);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser of _Unknown/func_00283E60. It is the same translation unit: GCC
// emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x2847A8), then the stub. Until
// that unit and its inline copies are one file, this unit compiles the initialiser's source so the stub can be compared
// (config/static_inits.txt names the symbols).
#include "_Unknown/func_00283E60.cpp"
#endif
