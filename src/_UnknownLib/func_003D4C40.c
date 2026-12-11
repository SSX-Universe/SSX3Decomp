#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4C40", PATHI_sortprojects);
#ifdef SKIP_ASM
// A path player slot (0x928 bytes).
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30; // the id
    void* Unknown34;        // the path data; 0 when the slot is free
    char Unknown38[0x928 - 0x38];
} tUnknownPathPlayer;

extern tUnknownPathPlayer D_00517610[4];

// Sorts the path slots that have data by id, lowest first, by swapping whole records (PATHI_sortPlayers in the
// DevvyDont decomp; name kept func_).
void PATHI_sortprojects(void)
{
    tUnknownPathPlayer swap;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 != 0) {
            for (j = i + 1; j < 4; j++) {
                if (D_00517610[j].Unknown34 != 0 && D_00517610[j].Unknown30 < D_00517610[i].Unknown30) {
                    swap = D_00517610[i];
                    D_00517610[i] = D_00517610[j];
                    D_00517610[j] = swap;
                }
            }
        }
    }
}
#endif
