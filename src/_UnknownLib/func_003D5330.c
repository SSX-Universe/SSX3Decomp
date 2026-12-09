#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5330", func_003D5330);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    int Unknown00;       // non-zero while the slot is in use
    char Unknown04[0x20];
    int Unknown24[24];   // the slot's 24 entries; a non-zero one is in use
    char Unknown84[0x928 - 0x84];
} tUnknownPathSlot; // 0x928

extern tUnknownPathSlot D_00517644[4];

// 95.74%: same behaviour (see docs/problematic_functions.md).
// Counts the entries in use across the slots whose bit (0x1000000 << slot) is set in the mask.
int func_003D5330(unsigned int mask)
{
    int count = 0;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        if (mask & (0x1000000 << i)) {
            if (D_00517644[i].Unknown00 != 0) {
                for (j = 0; j < 24; j++) {
                    if (D_00517644[i].Unknown24[j] != 0) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}
#endif
