#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD6F0", func_003CD6F0);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); the bit reader is func_003CD1F8.
typedef struct {
    const unsigned char* Unknown000; // the next byte
    unsigned int Unknown004;         // the bit buffer
    int Unknown008;                  // the number of bits in it
    int Unknown00C;
    int Unknown010;
    float Unknown014[64];            // a geometric ramp
    int Unknown114[12];
    int Unknown144[12];
    char Unknown174[0x680 - 0x174];
    int Unknown680;
} tUnknownDecoder;

unsigned int func_003CD1F8(tUnknownDecoder* decoder, int count);

// Starts decoding a block at data into decoder; with `parse` set, reads the header (a flag, two sizes and a
// table ramp) and clears the work buffers (name unknown).
void func_003CD6F0(int unused, const unsigned char* data, tUnknownDecoder* decoder, int parse)
{
    float base;
    float* ramp;
    int i;
    int* clear;
    int* clear2;
    decoder->Unknown008 = 8;
    decoder->Unknown000 = data + 1;
    decoder->Unknown004 = *data;
    if (parse) {
        decoder->Unknown00C = func_003CD1F8(decoder, 1);
        decoder->Unknown010 = 0x20 - func_003CD1F8(decoder, 4);
        decoder->Unknown014[0] = (float)(func_003CD1F8(decoder, 4) + 1) * 8.0f;
        base = (float)func_003CD1F8(decoder, 6) * 0.00100000005f + 1.04f;
        ramp = decoder->Unknown014;
        for (i = 62; i >= 0; i--) {
            ramp[1] = ramp[0] * base;
            ramp++;
        }
        clear = decoder->Unknown114;
        clear2 = decoder->Unknown144;
        for (i = 11; i >= 0; i--) {
            *clear++ = 0;
            *clear2++ = 0;
        }
        clear = &decoder->Unknown680;
        for (i = 0x143; i >= 0; i--) {
            *clear-- = 0;
        }
    }
}
#endif
