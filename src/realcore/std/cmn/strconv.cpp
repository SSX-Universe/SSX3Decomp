#include "common.h"
#include "ustr.h"
#include <stdio.h>

extern char D_00495D18[];

INCLUDE_ASM("realcore/std/cmn/strconv", USTR_strcpyA);
#ifdef SKIP_ASM
void USTR_strcpyA(unsigned short* dest, const char* src)
{
    while (*src != 0) {
        int escaped = 0;
        unsigned int value = 0;
        if (*src == '\\' && src[1] == 'x') {
            int i;
            escaped = 1;
            for (i = 0; i < 4 && src[i + 2] != 0; i++) {
                unsigned int digit;
                if ((unsigned char)(src[i + 2] - '0') < 10) {
                    digit = (unsigned char)src[i + 2] - '0';
                } else if ((unsigned char)(src[i + 2] - 'a') < 6) {
                    digit = (unsigned char)src[i + 2] - 'a' + 10;
                } else {
                    escaped = 0;
                    break;
                }
                value = value * 16 + digit;
            }
        }
        if (escaped) {
            *dest++ = value;
            src += 6;
        } else {
            *dest++ = (unsigned char)*src++;
        }
    }
    *dest = 0;
}
#endif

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

INCLUDE_RODATA("realcore/std/cmn/strconv", D_00495D18);

INCLUDE_RODATA("realcore/std/cmn/strconv", D_00495D20);

