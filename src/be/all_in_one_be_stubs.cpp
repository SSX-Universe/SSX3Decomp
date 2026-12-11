// Descriptive file name (marked): the $I/$D stubs of be/all_in_one_be's static initialiser (PSP __sti__all_in_one_be_cpp).
// The PS2 back end (be) code was built as one unity translation unit too: GCC emits the unit's functions, its deferred
// helpers and the initialiser (all_in_one_be, initialiser at 0x15B028), then the deferred inline copies (the
// inline/ units from 0x15BB00), then these stubs, so they can't share a unit with the initialiser.
#include "common.h"

INCLUDE_ASM("be/all_in_one_be_stubs", func_0015C8F0);

INCLUDE_ASM("be/all_in_one_be_stubs", func_0015C910);

#ifdef SKIP_ASM
// The initialiser's source, so the stubs can be compared (config/static_inits.txt names the symbols).
#include "be/all_in_one_be.cpp"
#endif
