#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0C20", PATHI_skiptoendwhile);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[8];
    unsigned int Unknown08; // flags; the byte at +9 is 1 on the last entry of a run
    char Unknown0C[4];
} tEntry; // 0x10 bytes

// Sets the 0x4000000 flag on the entries after `first` up to `last` (inclusive), stopping at the one whose byte at
// +9 is 1 (name unknown).
void PATHI_skiptoendwhile(tEntry* first, tEntry* last)
{
    tEntry* entry = first + 1;
    while (entry <= last && *((unsigned char*)&entry->Unknown08 + 1) != 1) {
        entry->Unknown08 |= 0x4000000;
        entry++;
    }
}
#endif
