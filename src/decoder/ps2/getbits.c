#include "common.h"
#include "mpeg2dec.h"

/* The MPEG-2 reference decoder's bit reader (mpeg2decode's getbits.c; the file name is the reference decoder's). */

INCLUDE_ASM("decoder/ps2/getbits", Initialize_Buffer);
#ifdef SKIP_ASM
void Initialize_Buffer(int data)
{
    layer_data* state = ld;
    state->Rdptr = (unsigned char*)data;
    state->Incnt = 0;
    state->Bfr = 0;
    Flush_Buffer(0);
}
#endif

INCLUDE_ASM("decoder/ps2/getbits", Show_Bits);
#ifdef SKIP_ASM
unsigned int Show_Bits(int n)
{
    return ld->Bfr >> (32 - n);
}
#endif

INCLUDE_ASM("decoder/ps2/getbits", Get_Bits1);
#ifdef SKIP_ASM
int Get_Bits1(void)
{
    return Get_Bits(1);
}
#endif

/* ORs the next byte into the buffer (the reader is taken through a pointer to the local, which gives retail's copy of
   the reader pointer). */
static inline void fillByte(layer_data** r, int bits)
{
    (*r)->Bfr |= *(*r)->Rdptr++ << (0x18 - bits);
}

INCLUDE_ASM("decoder/ps2/getbits", Flush_Buffer);
#ifdef SKIP_ASM
/* Drops n bits from the bit reader and refills its buffer a byte at a time. */
void Flush_Buffer(int n)
{
    layer_data* reader = ld;
    int bits;
    reader->Bfr <<= n;
    bits = reader->Incnt - n;
    while (bits < 0x19) {
        fillByte(&reader, bits);
        bits += 8;
    }
    ld->Incnt = bits;
}
#endif

INCLUDE_ASM("decoder/ps2/getbits", Get_Bits);
#ifdef SKIP_ASM
/* Reads the next bits and moves past them. */
int Get_Bits(int n)
{
    int value = Show_Bits(n);
    Flush_Buffer(n);
    return value;
}
#endif

INCLUDE_ASM("decoder/ps2/getbits", Flush_Buffer32);
#ifdef SKIP_ASM
/* Drops all 32 bits of the buffer and refills it a byte at a time. */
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

INCLUDE_ASM("decoder/ps2/getbits", Get_Bits32);
#ifdef SKIP_ASM
unsigned int Get_Bits32(void)
{
    unsigned int value = Show_Bits(32);
    Flush_Buffer32();
    return value;
}
#endif
