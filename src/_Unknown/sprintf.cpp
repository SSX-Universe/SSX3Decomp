#include "common.h"
#include "ustr.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/sprintf", sprintf__FPUsPCUse);
#ifdef SKIP_ASM
int sprintf(unsigned short* dest, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = USTR_vsprintf(dest, format, args);
    va_end(args);
    return result;
}
#endif
