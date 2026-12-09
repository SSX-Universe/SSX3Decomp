#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4E50", SNDPLATFORM_memlimits__Fii);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0000[0x1A9A];
    unsigned short Unknown1A9A; // the lowest value
    unsigned short Unknown1A9C; // an upper limit
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;

// 70.13%: same behaviour (see docs/problematic_functions.md).
// Sets the SPU memory limits (64-byte units, so a size rounds up to 64): the lower one starts at 0x141 units
// (-1 picks that), the upper one is at most 0x8000 (-1 picks that). Returns 0, or -8 if one is out of range.
int SNDPLATFORM_memlimits(int low, int high)
{
    if (low == -1) {
        low = 0x141;
    } else {
        low = (low + 0x3F) >> 6;
        if (low < 0x141) goto fail;
    }
    D_0050AD00.Unknown1A9A = low;
    if (high == -1) {
        D_0050AD00.Unknown1A9C = 0x8000;
        return 0;
    }
    high = (high + 0x3F) >> 6;
    if (high > 0x8000) goto fail;
    D_0050AD00.Unknown1A9C = high;
    return 0;
fail:
    return -8;
}

#endif
