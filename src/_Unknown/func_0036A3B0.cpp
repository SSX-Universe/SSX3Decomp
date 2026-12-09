#include "common.h"

INCLUDE_ASM("_Unknown/func_0036A3B0", func_0036A3B0);
#ifdef SKIP_ASM
#define SPREAD(x, shift, mask) ((((x) | ((x) << (shift))) & (mask)))
// Spreads the 8 bits of the argument to the even bit positions of a 16-bit value (Morton interleave step).
extern "C" unsigned int func_0036A3B0(unsigned int x)
{
    unsigned int a = x & 0xFF;
    unsigned int b = SPREAD(a, 4, 0xF0F);
    unsigned int c = SPREAD(b, 2, 0x3333);
    return SPREAD(c, 1, 0x5555);
}
#endif
