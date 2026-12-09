#include "common.h"

INCLUDE_ASM("_Unknown/func_0036A3E0", func_0036A3E0__FUsUs);
#ifdef SKIP_ASM
unsigned int func_0036A3B0(unsigned int x);

// Interleaves the low bytes of x and y into a 16-bit Morton code (x in the even bits, y in the odd bits).
unsigned int func_0036A3E0(unsigned short x, unsigned short y)
{
    return func_0036A3B0(x) | (func_0036A3B0(y) << 1);
}
#endif
