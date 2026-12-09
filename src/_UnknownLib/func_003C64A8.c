#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C64A8", func_003C64A8);
#ifdef SKIP_ASM
typedef struct {
    unsigned int low;
    unsigned int high;
} tUnknownWord64;

// Divides a 64-bit value by a 32-bit one, one bit at a time; the quotient is 32 bits (the high word of the
// value must be below the divisor).
unsigned int func_003C64A8(tUnknownWord64 value, unsigned int divisor)
{
    unsigned int low = value.low;
    unsigned int remainder = value.high;
    unsigned int quotient = 0;
    unsigned int bit = low >> 31;
    int i;
    for (i = 31; i >= 0; i--) {
        remainder = (remainder << 1) + bit;
        quotient <<= 1;
        if (remainder >= divisor) {
            remainder -= divisor;
            quotient++;
        }
        low <<= 1;
        bit = low >> 31;
    }
    return quotient;
}
#endif
