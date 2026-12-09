#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1290", func_003B1290);
#ifdef SKIP_ASM
typedef struct {
    const unsigned char* Unknown0; // the next byte
    unsigned int Unknown4;         // the bit buffer, read from the top
    int Unknown8;                  // 32 less than the number of bits in it
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;

// Drops count bits from the bit reader and refills its buffer a byte at a time (see func_003B1340).
void func_003B1290(int count)
{
    tUnknownBitReader* reader = D_0050A088;
    int bits;
    reader->Unknown4 <<= count;
    bits = reader->Unknown8 - count;
    if (bits < 0x19) {
        do {
            reader->Unknown4 |= *reader->Unknown0++ << (0x18 - bits);
            bits += 8;
        } while (bits < 0x19);
    }
    D_0050A088->Unknown8 = bits;
}
#endif
