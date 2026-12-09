#include "common.h"

INCLUDE_ASM("_Unknown/func_002108F8", func_002108F8__Fv);
#ifdef SKIP_ASM
struct tUnknown2108F8Entry {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
};

extern tUnknown2108F8Entry D_004C8BC8[6];
extern int D_004A2760;

// Partial, 74% (same behaviour; see docs/problematic_functions.md, func_002108F8): retail has no entry test and
// keeps the base in v0/v1; it also stores the final 0 from v0 (the loop's exit test).
// Resets six 0x18-byte entries (first word 1, the rest 0) and clears a count.
void func_002108F8()
{
    tUnknown2108F8Entry* end = &D_004C8BC8[6];
    for (tUnknown2108F8Entry* entry = D_004C8BC8; entry < end; entry++) {
        entry->Unknown00 = 1;
        entry->Unknown04 = 0;
        entry->Unknown08 = 0;
        entry->Unknown0C = 0;
        entry->Unknown10 = 0;
        entry->Unknown14 = 0;
    }
    D_004A2760 = 0;
}
#endif
