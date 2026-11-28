#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/strcpy_002C2580", strcpy__FPcPCUs);
#ifdef SKIP_ASM
char* strcpy(char* dest, const unsigned short* src)
{
    char* start = dest;
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
    return start;
}
#endif
