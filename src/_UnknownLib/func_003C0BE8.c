#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C0BE8", SNDDRV_freegroupvoice);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x2F];
    unsigned char Unknown2F;
    unsigned char Unknown30;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 sndgs;
void SNDVOICEI_free__Fi(int voice);

// Frees a voice given by its index within the group.
void SNDDRV_freegroupvoice(int index)
{
    index += sndgs.Unknown30;
    index += sndgs.Unknown2F;
    SNDVOICEI_free__Fi(index);
}
#endif
