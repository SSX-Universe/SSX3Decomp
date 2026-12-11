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

extern tUnknownPathPlayer pfstates[4];

// Sorts the path slots that have data by id, lowest first, by swapping whole records (PATHI_sortPlayers in the
// DevvyDont decomp; name kept func_).
void PATHI_sortprojects(void)
{
    tUnknownPathPlayer swap;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        if (pfstates[i].Unknown34 != 0) {
            for (j = i + 1; j < 4; j++) {
                if (pfstates[j].Unknown34 != 0 && pfstates[j].Unknown30 < pfstates[i].Unknown30) {
                    swap = pfstates[i];
                    pfstates[i] = pfstates[j];
                    pfstates[j] = swap;
                }
            }
        }
    }
}
#endif
