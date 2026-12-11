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

extern tUnknown00517610 pfstates[];
extern unsigned int pflock; // the selected id (0: none selected yet, -1: nothing selected)
extern tUnknown00517610* pfstate; // the selected slot

// Selects a slot (the inlined body of the slot selection routine).
static inline int selectSlot(int i)
{
    if (pflock == 0) {
        pflock = 0xFFFFFFFF;
    }
    if ((unsigned int)i < 4 && pfstates[i].Unknown34 != 0) {
        pflock = pfstates[i].Unknown30;
        pfstate = &pfstates[i];
        return pflock;
    }
    if (i != -1) {
        pflock = 0;
    }
    return pflock;
}

// Selects the slot in use whose id equals the argument and returns the selected id, 0 when none matches.
int PATHI_switchvoice(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Unknown34 != 0 && pfstates[i].Unknown30 == id) {
            return selectSlot(i);
        }
    }
    return 0;
}
#endif
