#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2218", PATHI_clearalleventfilters);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xC];
    unsigned int Unknown0C; // bit 29 is the flag (see PATHI_seteventfilter)
} tUnknownEntry;

typedef struct {
    char Unknown00[0xF];
    unsigned char Unknown0F; // the number of entries
} tUnknownHeader;

typedef struct {
    char Unknown00[0x34];
    char* Unknown34; // the header and entries, addressed by byte offset
    char Unknown38[8];
    short* Unknown40; // entry offsets in words, by index
} tUnknownTable;

extern tUnknownTable* D_0044F420;

// Clears bit 29 of every entry in the table (name unknown).
void PATHI_clearalleventfilters(void)
{
    int i;
    for (i = 0; i < ((tUnknownHeader*)D_0044F420->Unknown34)->Unknown0F; i++) {
        tUnknownEntry* entry = (tUnknownEntry*)(D_0044F420->Unknown34 + D_0044F420->Unknown40[i] * 4);
        if (entry) {
            entry->Unknown0C &= ~0x20000000;
        }
    }
}
#endif
