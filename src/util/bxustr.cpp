#include "common.h"
#include "util/bxustr.h"
#include "ustr.h"
#include <stdarg.h>
#include <string.h>

INCLUDE_ASM("util/bxustr", strlen__FPCUs);
#ifdef SKIP_ASM
int strlen(const unsigned short* s)
{
    int len = 0;

    while (*s++) {
        len++;
    }
    return len;
}
#endif

INCLUDE_ASM("util/bxustr", strcpy__FPUsPCUs);
#ifdef SKIP_ASM
unsigned short* strcpy(unsigned short* d, const unsigned short* s)
{
    unsigned short* t = d;

    while (*s) {
        *d++ = *s++;
    }
    *d = 0;
    return t;
}
#endif

INCLUDE_ASM("util/bxustr", strcpy__FPUsPCc);
#ifdef SKIP_ASM
unsigned short* strcpy(unsigned short* d, const char* s)
{
    unsigned short* t = d;
    while (*s != 0) {
        *d++ = *s++;
    }
    *d = 0;
    return t;
}
#endif

INCLUDE_ASM("util/bxustr", strcpy__FPcPCUs);
#ifdef SKIP_ASM
char* strcpy(char* d, const unsigned short* s)
{
    char* start = d;
    while (*s != 0) {
        *d++ = *s++;
    }
    *d = 0;
    return start;
}
#endif

INCLUDE_ASM("util/bxustr", strncpy__FPUsPCUsi);
#ifdef SKIP_ASM
// Copies at most size characters of a 16-bit string and terminates it.
unsigned short* strncpy(unsigned short* dest, const unsigned short* src, int size)
{
    unsigned short* start = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return start;
}
#endif

INCLUDE_ASM("util/bxustr", strncpy__FPUsPCci);
#ifdef SKIP_ASM
// Widens at most size characters of a string into 16-bit units.
unsigned short* strncpy(unsigned short* dest, const char* src, int size)
{
    unsigned short* result = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("util/bxustr", strncpy__FPcPCUsi);
#ifdef SKIP_ASM
// Narrows at most size 16-bit units into a string.
char* strncpy(char* dest, const unsigned short* src, int size)
{
    char* result = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("util/bxustr", strcat__FPUsPCUs);
#ifdef SKIP_ASM
// Appends a 16-bit string.
unsigned short* strcat(unsigned short* d, const unsigned short* s)
{
    while (*d) {
        d++;
    }
    return strcpy(d, s);
}
#endif

INCLUDE_ASM("util/bxustr", sprintf__FPUsPCUse);
#ifdef SKIP_ASM
void sprintf(unsigned short* s, const unsigned short* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    USTR_vsprintf(s, fmt, args);
    va_end(args);
}
#endif

INCLUDE_ASM("util/bxustr", usprintf__FPUsPCce);
#ifdef SKIP_ASM
// sprintf into a UTF-16 string, with an ASCII format.
void usprintf(unsigned short* s, const char* fmt, ...)
{
    unsigned short wideFormat[1024];
    unsigned short* out = wideFormat;
    int length = strlen(fmt);
    for (int i = 0; i < length; i++) {
        *out++ = *fmt++;
    }
    *out = 0;

    va_list args;
    va_start(args, fmt);
    USTR_vsprintf(s, wideFormat, args);
}
#endif

INCLUDE_ASM("util/bxustr", sprintf__FPUsPCce);
#ifdef SKIP_ASM
// The UTF-16 overload of sprintf, with an ASCII format.
void sprintf(unsigned short* s, const char* fmt, ...)
{
    unsigned short wideFormat[1024];
    unsigned short* out = wideFormat;
    int length = strlen(fmt);
    for (int i = 0; i < length; i++) {
        *out++ = *fmt++;
    }
    *out = 0;

    va_list args;
    va_start(args, fmt);
    USTR_vsprintf(s, wideFormat, args);
}
#endif

INCLUDE_ASM("util/bxustr", strtolower__FPc);
#ifdef SKIP_ASM
// Makes the string's ASCII letters lower case (PSP name: the PSP DWARF declares strtolower(char*) in bxustr).
void strtolower(char* string)
{
    while (*string) {
        if (*string >= 'A' && *string <= 'Z') {
            *string += 'a' - 'A';
        }
        string++;
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned char kSjisTrailRanges[6] = {79, 48, 96, 65, 129, 97};
#endif
