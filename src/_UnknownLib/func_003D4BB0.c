#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4BB0", PATHI_switchvoice);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x30];
    int Unknown30;       // the id (class and group byte)
    int Unknown34;       // non-zero while the slot is in use
    char Unknown38[0x8F0];
} tUnknown00517610; // 0x928

extern tUnknown00517610 D_00517610[];
extern unsigned int D_0044F430; // the selected id (0: none selected yet, -1: nothing selected)
extern tUnknown00517610* D_0044F420; // the selected slot

// Selects a slot (the inlined body of the slot selection routine).
static inline int selectSlot(int i)
{
    if (D_0044F430 == 0) {
        D_0044F430 = 0xFFFFFFFF;
    }
    if ((unsigned int)i < 4 && D_00517610[i].Unknown34 != 0) {
        D_0044F430 = D_00517610[i].Unknown30;
        D_0044F420 = &D_00517610[i];
        return D_0044F430;
    }
    if (i != -1) {
        D_0044F430 = 0;
    }
    return D_0044F430;
}

// Selects the slot in use whose id equals the argument and returns the selected id, 0 when none matches.
int PATHI_switchvoice(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 != 0 && D_00517610[i].Unknown30 == id) {
            return selectSlot(i);
        }
    }
    return 0;
}
#endif
