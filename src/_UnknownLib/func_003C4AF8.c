#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4AF8", func_003C4AF8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0000[0x1A9A];
    unsigned short Unknown1A9A; // the lowest value
    unsigned short Unknown1A9C; // two upper limits
    unsigned short Unknown1A9E;
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;

// Clips a start and count to the limits.
void func_003C4AF8(int* start, int* count)
{
    {
        int lowest = D_0050AD00.Unknown1A9A;
        int value = *start;
        if (value < lowest) {
            *start = lowest;
            *count -= lowest - value;
        }
    }
    if (D_0050AD00.Unknown1A9C < *start + *count) {
        *count = D_0050AD00.Unknown1A9C - *start;
    }
    if (D_0050AD00.Unknown1A9E < *start + *count) {
        *count = D_0050AD00.Unknown1A9E - *start;
    }
}
#endif
