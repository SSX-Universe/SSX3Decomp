#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE0E0", func_003CE0E0);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x28];
    short Unknown28; // the index to use instead, or -1
    char Unknown2A[0x8C - 0x2A];
} tUnknownEntry;

typedef struct {
    char Unknown000[0x2F];
    unsigned char Unknown2F;
    unsigned char Unknown30;
    char Unknown31[0x1F0 - 0x31];
    tUnknownEntry* Unknown1F0;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 D_0050A8E8;

// Looks an entry up by its index within the group and returns the index it redirects to (itself when it has none).
int func_003CE0E0(int index)
{
    tUnknownEntry* entry;
    index += D_0050A8E8.Unknown30;
    index += D_0050A8E8.Unknown2F;
    entry = &D_0050A8E8.Unknown1F0[index];
    return entry->Unknown28 == -1 ? index : entry->Unknown28;
}
#endif
