// Descriptive file name (marked): the $I/$D stubs of ai/all_in_one_ai's static initialiser (PSP __sti__all_in_one_ai_cpp).
// The PS2 ai code was built as one unity translation unit too: GCC emits the unit's functions, its deferred
// helpers and the initialiser (all_in_one_ai, initialiser at 0x13FB20), then the deferred inline copies (the
// inline/ units from 0x140680), then these stubs, so they can't share a unit with the initialiser.
#include "common.h"

INCLUDE_ASM("ai/all_in_one_ai_stubs", func_001448B8);

#ifdef SKIP_ASM
// The initialiser's source, so the stubs can be compared (config/static_inits.txt names the symbols).
#include "ai/all_in_one_ai.cpp"
#endif
