#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2640", func_002C2640__FPcPCUsi);
#ifdef SKIP_ASM
// Narrows at most size 16-bit units into a string.
char* func_002C2640(char* dest, const unsigned short* src, int size)
{
    char* result = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return result;
}
#endif
