#include "common.h"
#include "mpeg2dec.h"

INCLUDE_ASM("_UnknownLib/func_003B1340", Flush_Buffer32);
#ifdef SKIP_ASM
extern layer_data* ld;

// ORs the next byte into the buffer (the reader is taken through a pointer to the local, as in the PSP/devvy shape,
// which gives retail's copy of the reader pointer).
static inline void fillByte(layer_data** r, int bits)
{
    (*r)->Bfr |= *(*r)->Rdptr++ << (0x18 - bits);
}

// Refills the bit reader's buffer a byte at a time (name unknown).
void Flush_Buffer32(void)
{
    layer_data* reader = ld;
    int bits;
    reader->Bfr = 0;
    bits = reader->Incnt - 0x20;
    while (bits < 0x19) {
        fillByte(&reader, bits);
        bits += 8;
    }
    ld->Incnt = bits;
}
#endif
