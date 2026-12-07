#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DC038", func_003DC038);
#ifdef SKIP_ASM
unsigned short* func_003DBFD8(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits);

// Writes the digits of value's magnitude backwards from end.
unsigned short* func_003DC038(unsigned short* end, int value, unsigned int base, const unsigned short* digits)
{
    if (value < 0) {
        value = -value;
    }
    return func_003DBFD8(end, value, base, digits);
}
#endif
