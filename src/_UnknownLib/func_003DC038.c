#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DC038", output_signed);
#ifdef SKIP_ASM
unsigned short* output_unsigned(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits);

// Writes the digits of value's magnitude backwards from end.
unsigned short* output_signed(unsigned short* end, int value, unsigned int base, const unsigned short* digits)
{
    if (value < 0) {
        value = -value;
    }
    return output_unsigned(end, value, base, digits);
}
#endif
