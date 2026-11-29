#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_002C25B8", func_002C25B8__FPUsPCUsi);
#ifdef SKIP_ASM
// Copies at most size characters of a 16-bit string and terminates it.
unsigned short* func_002C25B8(unsigned short* dest, const unsigned short* src, int size)
{
    unsigned short* start = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return start;
}
#endif
