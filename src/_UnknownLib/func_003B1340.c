#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1340", Flush_Buffer32);
#ifdef SKIP_ASM
typedef struct {
    const unsigned char* Unknown0; // the next byte
    unsigned int Unknown4;         // the bit buffer, read from the top
    int Unknown8;                  // 32 less than the number of bits in it
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;

// ORs the next byte into the buffer (the reader is taken through a pointer to the local, as in the PSP/devvy shape,
// which gives retail's copy of the reader pointer).
static inline void fillByte(tUnknownBitReader** r, int bits)
{
    (*r)->Unknown4 |= *(*r)->Unknown0++ << (0x18 - bits);
}

// Refills the bit reader's buffer a byte at a time (name unknown).
void Flush_Buffer32(void)
{
    tUnknownBitReader* reader = D_0050A088;
    int bits;
    reader->Unknown4 = 0;
    bits = reader->Unknown8 - 0x20;
    while (bits < 0x19) {
        fillByte(&reader, bits);
        bits += 8;
    }
    D_0050A088->Unknown8 = bits;
}
#endif
