#include "common.h"
#include "ustr.h"
#include <stdio.h>

extern char D_00495D18[];

INCLUDE_ASM("realcore/std/cmn/strconv", USTR_strcpyA);

INCLUDE_ASM("realcore/std/cmn/strconv", USTR_strcpyW);
#ifdef SKIP_ASM
// Narrows a wide string. A character above 0xFF, and a backslash followed by 'x', is written as a "\\x%04x"
// escape (the six-character format string D_00495D18, in unsplit .rodata).
void USTR_strcpyW(char* dest, const unsigned short* src)
{
    while (*src != 0) {
        if (*src >= 0x100 || (*src == '\\' && src[1] == 'x')) {
            sprintf(dest, D_00495D18, *src);
            dest += 6;
        } else {
            *dest = *src;
            dest++;
        }
        src++;
    }
    *dest = 0;
}
#endif
