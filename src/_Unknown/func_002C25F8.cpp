#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_002C25F8", func_002C25F8__FPUsPCci);
#ifdef SKIP_ASM
// Widens at most size characters of a string into 16-bit units.
unsigned short* func_002C25F8(unsigned short* dest, const char* src, int size)
{
    unsigned short* result = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return result;
}
#endif
