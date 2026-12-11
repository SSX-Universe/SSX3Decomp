// Descriptive file name (marked): the $I/$D stubs of fe/all_in_one_fe's static initialiser (PSP __sti__all_in_one_fe_cpp).
// The PS2 front end (fe, first unity unit) code was built as one unity translation unit too: GCC emits the unit's functions, its deferred
// helpers and the initialiser (all_in_one_fe, initialiser at 0x1DBC98), then the deferred inline copies (the
// inline/ units from 0x1DC900), then these stubs, so they can't share a unit with the initialiser.
#include "common.h"

INCLUDE_ASM("fe/all_in_one_fe_stubs", func_001E12B0);

INCLUDE_ASM("fe/all_in_one_fe_stubs", func_001E12D0);

#ifdef SKIP_ASM
// The initialiser's source, so the stubs can be compared (config/static_inits.txt names the symbols).
#include "fe/all_in_one_fe.cpp"
#endif
