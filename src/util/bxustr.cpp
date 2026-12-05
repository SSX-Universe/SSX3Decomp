#include "common.h"
#include "util/bxustr.h"
#include "ustr.h"
#include <stdarg.h>
#include <string.h>

INCLUDE_ASM("util/bxustr", strlen__FPCUs);
#ifdef SKIP_ASM
int strlen(const unsigned short* string)
{
    int length = 0;

    while (*string++) {
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("util/bxustr", strcpy__FPUsPCUs);
#ifdef SKIP_ASM
unsigned short* strcpy(unsigned short* dest, const unsigned short* src)
{
    unsigned short* result = dest;

    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("util/bxustr", strcpy__FPUsPCc);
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

INCLUDE_ASM("util/bxustr", strcpy__FPcPCUs);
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

INCLUDE_ASM("util/bxustr", func_002C25B8__FPUsPCUsi);
#ifdef SKIP_ASM
// Copies at most size characters of a 16-bit string and terminates it.
unsigned short* func_002C25B8(unsigned short* dest, const unsigned short* src, int size)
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

INCLUDE_ASM("util/bxustr", func_002C25F8__FPUsPCci);
#ifdef SKIP_ASM
// Widens at most size characters of a string into 16-bit units.
unsigned short* func_002C25F8(unsigned short* dest, const char* src, int size)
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

INCLUDE_ASM("util/bxustr", func_002C2640__FPcPCUsi);
#ifdef SKIP_ASM
// Narrows at most size 16-bit units into a string.
char* func_002C2640(char* dest, const unsigned short* src, int size)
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

INCLUDE_ASM("util/bxustr", func_002C2688__FPUsPCUs);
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

INCLUDE_ASM("util/bxustr", sprintf__FPUsPCUse);
#ifdef SKIP_ASM
void sprintf(unsigned short* dest, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    USTR_vsprintf(dest, format, args);
    va_end(args);
}
#endif

INCLUDE_ASM("util/bxustr", usprintf__FPUsPCce);
#ifdef SKIP_ASM
// sprintf into a UTF-16 string, with an ASCII format.
void usprintf(unsigned short* dest, const char* format, ...)
{
    unsigned short wideFormat[1024];
    unsigned short* out = wideFormat;
    int length = strlen(format);
    for (int i = 0; i < length; i++) {
        *out++ = *format++;
    }
    *out = 0;

    va_list args;
    va_start(args, format);
    USTR_vsprintf(dest, wideFormat, args);
}
#endif

INCLUDE_ASM("util/bxustr", sprintf__FPUsPCce);
#ifdef SKIP_ASM
// The UTF-16 overload of sprintf, with an ASCII format.
void sprintf(unsigned short* dest, const char* format, ...)
{
    unsigned short wideFormat[1024];
    unsigned short* out = wideFormat;
    int length = strlen(format);
    for (int i = 0; i < length; i++) {
        *out++ = *format++;
    }
    *out = 0;

    va_list args;
    va_start(args, format);
    USTR_vsprintf(dest, wideFormat, args);
}
#endif
