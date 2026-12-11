#include "common.h"
#include "mpeg2dec.h"

INCLUDE_ASM("_UnknownLib/func_003B1290", Flush_Buffer);
#ifdef SKIP_ASM
extern layer_data* ld;

// ORs the next byte into the buffer (the reader is taken through a pointer to the local, which gives retail's copy of
// the reader pointer; see Flush_Buffer32).
static inline void fillByte(layer_data** r, int bits)
{
    (*r)->Bfr |= *(*r)->Rdptr++ << (0x18 - bits);
}

// Drops count bits from the bit reader and refills its buffer a byte at a time (see Flush_Buffer32).
void Flush_Buffer(int count)
{
    layer_data* reader = ld;
    int bits;
    reader->Bfr <<= count;
    bits = reader->Incnt - count;
    while (bits < 0x19) {
        fillByte(&reader, bits);
        bits += 8;
    }
    ld->Incnt = bits;
}
#endif
