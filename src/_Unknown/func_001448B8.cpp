#include "common.h"

INCLUDE_ASM("_Unknown/func_001448B8", func_001448B8);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser of _Unknown/func_0013FB20 (the AI unit). It is the same
// translation unit: GCC emits the initialiser, then the unit's deferred inline copies (the inline/ units from
// 0x140680), then this stub. Until that unit and its inline copies are one file, this unit compiles the
// initialiser's source so the stub can be compared (config/static_inits.txt names the symbols).
#include "_Unknown/func_0013FB20.cpp"
#endif
