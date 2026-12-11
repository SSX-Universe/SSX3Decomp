#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1290", Flush_Buffer);
#ifdef SKIP_ASM
typedef struct {
    const unsigned char* Unknown0; // the next byte
    unsigned int Unknown4;         // the bit buffer, read from the top
    int Unknown8;                  // 32 less than the number of bits in it
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;

// ORs the next byte into the buffer (the reader is taken through a pointer to the local, which gives retail's copy of
// the reader pointer; see Flush_Buffer32).
static inline void fillByte(tUnknownBitReader** r, int bits)
{
    (*r)->Unknown4 |= *(*r)->Unknown0++ << (0x18 - bits);
}

// Drops count bits from the bit reader and refills its buffer a byte at a time (see Flush_Buffer32).
void Flush_Buffer(int count)
{
    tUnknownBitReader* reader = D_0050A088;
    int bits;
    reader->Unknown4 <<= count;
    bits = reader->Unknown8 - count;
    while (bits < 0x19) {
        fillByte(&reader, bits);
        bits += 8;
    }
    D_0050A088->Unknown8 = bits;
}
#endif
