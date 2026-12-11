#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4AF8", SNDDRV_clipsegment);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0000[0x1A9A];
    unsigned short Unknown1A9A; // the lowest value
    unsigned short Unknown1A9C; // two upper limits
    unsigned short Unknown1A9E;
} tUnknown0050AD00;

extern tUnknown0050AD00 SndDrvPs2;

// Clips a start and count to the limits.
void SNDDRV_clipsegment(int* start, int* count)
{
    {
        int lowest = SndDrvPs2.Unknown1A9A;
        int value = *start;
        if (value < lowest) {
            *start = lowest;
            *count -= lowest - value;
        }
    }
    if (SndDrvPs2.Unknown1A9C < *start + *count) {
        *count = SndDrvPs2.Unknown1A9C - *start;
    }
    if (SndDrvPs2.Unknown1A9E < *start + *count) {
        *count = SndDrvPs2.Unknown1A9E - *start;
    }
}
#endif
