#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/strcpy_002C2540", strcpy__FPUsPCc);
#ifdef SKIP_ASM
unsigned short* strcpy(unsigned short* dest, const char* src)
{
    unsigned short* start = dest;
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
    return start;
}
#endif
