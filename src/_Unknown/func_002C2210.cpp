#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2210", func_002C2210__FPvPUsPCc);
#ifdef SKIP_ASM
unsigned short func_002C2338(unsigned char c);

// Converts a NUL-terminated byte string to 16-bit characters through func_002C2338 (the first argument is unused).
void func_002C2210(void*, unsigned short* dest, const char* src)
{
    while (*src) {
        *dest++ = func_002C2338(*src++);
    }
    *dest = 0;
}
#endif
