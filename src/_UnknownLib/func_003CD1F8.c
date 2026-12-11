#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD1F8", getbits);
#ifdef SKIP_ASM
typedef struct {
    const unsigned char* Unknown0; // the next byte
    unsigned int Unknown4;         // the bit buffer, read from the bottom
    int Unknown8;                  // the number of bits in it
} tUnknown003CD1F8;

extern unsigned int sndbitmask[]; // bit masks by count

// Reads count bits.
unsigned int getbits(tUnknown003CD1F8* stream, int count)
{
    unsigned int result = stream->Unknown4 & sndbitmask[count];
    stream->Unknown4 >>= count;
    stream->Unknown8 -= count;
    if (stream->Unknown8 < 8) {
        stream->Unknown4 |= *stream->Unknown0++ << stream->Unknown8;
        stream->Unknown8 += 8;
    }
    return result;
}
#endif
