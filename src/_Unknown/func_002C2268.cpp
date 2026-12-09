#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2268", func_002C2268__FPvPcPCs);
#ifdef SKIP_ASM
// Unnamed: converts one Shift-JIS character to ASCII (0 when it has no ASCII form).
char func_002C2430(short c);

// Unnamed (devvy: cMemCard::ShiftJISToAscii; the first argument is an unused this): converts a zero-terminated
// string of 16-bit Shift-JIS characters to ASCII, ending the output with a 0.
void func_002C2268(void* self, char* dst, const short* src)
{
    for (; *src != 0; src++, dst++) {
        *dst = func_002C2430(*src);
    }
    *dst = 0;
}
#endif
