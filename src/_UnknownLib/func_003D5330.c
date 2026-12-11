#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5330", PATH_numtracks);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;       // non-zero while the slot is in use
    char Unknown38[0x20];
    int Unknown58[24];   // the slot's 24 entries; a non-zero one is in use
    char UnknownB8[0x928 - 0xB8];
} tUnknownPathSlot; // 0x928

extern tUnknownPathSlot D_00517610[4];

// Counts the entries in use across the slots whose bit (0x1000000 << slot) is set in the mask.
int PATH_numtracks(unsigned int mask)
{
    int count = 0;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        if (mask & (0x1000000 << i)) {
            if (D_00517610[i].Unknown34 != 0) {
                for (j = 0; j < 24; j++) {
                    if (D_00517610[i].Unknown58[j] != 0) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}
#endif
