#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C64A8", func_003C64A8);
#ifdef SKIP_ASM
typedef struct {
    unsigned int lo;
    unsigned int hi;
} tUnknownWord64;

// Divides a 64-bit value by a 32-bit one, one bit at a time (SNDI_divide64); the quotient is 32 bits.
unsigned int func_003C64A8(tUnknownWord64 x, unsigned int divisor)
{
    unsigned int lo, hi, quotient;
    int i;
    lo = x.lo;
    hi = x.hi;
    quotient = 0;
    for (i = 31; i >= 0; i--) {
        hi <<= 1;
        hi += lo >> 31;
        quotient <<= 1;
        lo <<= 1;
        if (hi >= divisor) {
            hi -= divisor;
            quotient++;
        }
    }
    return quotient;
}
#endif
