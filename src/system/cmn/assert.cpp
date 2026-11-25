#include "common.h"
#include <stdarg.h>
#include <stdio.h>
#include "debug.h"

INCLUDE_ASM("system/cmn/assert", DEBUG_trace);
#ifdef SKIP_ASM
void DEBUG_trace(const char* format, ...)
{
    char text[0x200];
    va_list args;
    va_start(args, format);
    vsprintf(text, format, args);
    va_end(args);
    PRINT_string(2, text);
}
#endif

