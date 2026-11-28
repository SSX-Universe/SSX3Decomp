#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/strcpy", strcpy__FPUsPCUs);
#ifdef SKIP_ASM
unsigned short* strcpy(unsigned short* dest, const unsigned short* src)
{
    unsigned short* result = dest;

    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
    return result;
}
#endif
