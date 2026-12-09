#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1340", func_003B1340);
#ifdef SKIP_ASM
typedef struct {
    const unsigned char* Unknown0; // the next byte
    unsigned int Unknown4;         // the bit buffer, read from the top
    int Unknown8;                  // 32 less than the number of bits in it
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;

// Refills the bit reader's buffer a byte at a time (name unknown).
void func_003B1340(void)
{
    tUnknownBitReader* reader = D_0050A088;
    int bits = reader->Unknown8 - 0x20;
    reader->Unknown4 = 0;
    if (bits < 0x19) {
        tUnknownBitReader* r = reader;
        do {
            r->Unknown4 |= *r->Unknown0++ << (0x18 - bits);
            bits += 8;
        } while (bits < 0x19);
    }
    D_0050A088->Unknown8 = bits;
}
#endif
