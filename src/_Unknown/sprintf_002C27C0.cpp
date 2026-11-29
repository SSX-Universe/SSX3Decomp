#include "common.h"
#include <stdarg.h>
#include <string.h>
#include "ustr.h"

INCLUDE_ASM("_Unknown/sprintf_002C27C0", sprintf__FPUsPCce);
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
