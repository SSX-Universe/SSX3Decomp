#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D21C0", PATHI_seteventfilter);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xC];
    unsigned char Unknown0C; // the index
} tUnknownObject;

typedef struct {
    char Unknown00[0xC];
    unsigned int Unknown0C; // bit 29 is the flag
} tUnknownEntry;

typedef struct {
    char Unknown00[0x34];
    char* Unknown34; // entries, addressed by byte offset
    char Unknown38[8];
    short* Unknown40; // entry offsets in words, by index
} tUnknownTable;

extern tUnknownTable* D_0044F420;

// Sets or clears bit 29 of the object's entry in the table (name unknown).
void PATHI_seteventfilter(tUnknownObject* object, int on)
{
    tUnknownTable* table = D_0044F420;
    tUnknownEntry* entry = (tUnknownEntry*)(table->Unknown34 + table->Unknown40[object->Unknown0C] * 4);
    if (entry) {
        entry->Unknown0C = (entry->Unknown0C & ~0x20000000) | ((on & 1) << 29);
    }
}
#endif
