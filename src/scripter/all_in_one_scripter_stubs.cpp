#include "common.h"

INCLUDE_ASM("scripter/all_in_one_scripter_stubs", func_00284B80);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser of scripter/all_in_one_scripter. It is the same translation unit: GCC
// emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x2847A8), then the stub. Until
// that unit and its inline copies are one file, this unit compiles the initialiser's source so the stub can be compared
// (config/static_inits.txt names the symbols).
#include "scripter/all_in_one_scripter.cpp"
#endif
