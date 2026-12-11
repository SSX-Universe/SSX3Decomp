#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2210", AsciiToShiftJIS__FPvPUsPCc);
#ifdef SKIP_ASM
unsigned short asciiToShiftJIS(unsigned char c);

// Converts a NUL-terminated byte string to 16-bit characters through asciiToShiftJIS (the first argument is unused).
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src)
{
    while (*src) {
        *dest++ = asciiToShiftJIS(*src++);
    }
    *dest = 0;
}
#endif
