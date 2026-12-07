#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBFD8", func_003DBFD8);
#ifdef SKIP_ASM
// Writes value in the given base backwards from end, using digits; returns the first character.
unsigned short* func_003DBFD8(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits)
{
    if (value == 0) {
        *--end = digits[0];
    } else {
        do {
            *--end = digits[value % base];
            value /= base;
        } while (value);
    }
    return end;
}
#endif
