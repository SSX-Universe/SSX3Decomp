#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_002C2688", func_002C2688__FPUsPCUs);
#ifdef SKIP_ASM
// Appends a 16-bit string.
unsigned short* func_002C2688(unsigned short* dest, const unsigned short* src)
{
    while (*dest) {
        dest++;
    }
    return strcpy(dest, src);
}
#endif
