#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2268", ShiftJISToAscii__FPvPcPCs);
#ifdef SKIP_ASM
// Unnamed: converts one Shift-JIS character to ASCII (0 when it has no ASCII form).
char shiftJISToAscii(int c);

// Unnamed (devvy: cMemCard::ShiftJISToAscii; the first argument is an unused this): converts a zero-terminated
// string of 16-bit Shift-JIS characters to ASCII, ending the output with a 0.
void ShiftJISToAscii(void* self, char* dst, const short* src)
{
    for (; *src != 0; src++, dst++) {
        *dst = shiftJISToAscii(*src);
    }
    *dst = 0;
}
#endif
