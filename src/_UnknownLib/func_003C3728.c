#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C3728", SNDDRV_azimuthgains);
#ifdef SKIP_ASM
extern short sndanglegains[]; // pairs of 16-bit values, 128 entries (names unknown)

// Looks up the pair of values for an angle (the top bits of a 32-bit angle pick it) and gives them as floats in -1 to 1.
void SNDDRV_azimuthgains(unsigned int angle, float* out)
{
    char* base = (char*)sndanglegains;
    short* in;
    int i;
    in = (short*)(base + ((angle >> 6) & 0x3FC));
    for (i = 1; i >= 0; i--) {
        *out++ = (float)*in++ / 32767.0f;
    }
}
#endif
