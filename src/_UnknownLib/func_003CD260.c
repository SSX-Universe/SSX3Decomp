#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD260", func_003CD260);
#ifdef SKIP_ASM
typedef struct {
    unsigned char* Unknown0; // the next byte to read
    unsigned int Unknown4;   // the bits not yet used
    int Unknown8;            // how many of them
} tUnknownBitReader;

// Drops count bits, refilling a byte when fewer than 8 are left.
void func_003CD260(tUnknownBitReader* reader, int count)
{
    reader->Unknown4 >>= count;
    reader->Unknown8 -= count;
    if (reader->Unknown8 < 8) {
        reader->Unknown4 |= *reader->Unknown0++ << reader->Unknown8;
        reader->Unknown8 += 8;
    }
}
#endif
