#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C0BE8", func_003C0BE8);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x2F];
    unsigned char Unknown2F;
    unsigned char Unknown30;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 D_0050A8E8;
void SNDVOICEI_free__Fi(int voice);

// Frees a voice given by its index within the group.
void func_003C0BE8(int index)
{
    index += D_0050A8E8.Unknown30;
    index += D_0050A8E8.Unknown2F;
    SNDVOICEI_free__Fi(index);
}
#endif
