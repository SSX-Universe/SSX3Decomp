#include "common.h"

INCLUDE_ASM("bx/meminfoman", memlog2__Fi);
#ifdef SKIP_ASM
// The base-2 logarithm of a positive value, rounded up, without branches: the leading zeros are counted by
// narrowing the window (16, 8, 4, 2, 1 bits), and a value that isn't a power of two adds one.
int memlog2(int value)
{
    int zeros = ((value - 0x10000) >> 31) & 16;
    int bits = value << zeros;
    int shift = ((bits - 0x1000000) >> 31) & 8;
    bits <<= shift;
    zeros += shift;
    shift = ((bits - 0x10000000) >> 31) & 4;
    bits <<= shift;
    zeros += shift;
    shift = ((bits - 0x40000000) >> 31) & 2;
    bits <<= shift;
    zeros += shift;
    zeros += 1 + (bits >> 31);
    zeros += -(value & (value - 1)) >> 31;
    return zeros ^ 31;
}
#endif

