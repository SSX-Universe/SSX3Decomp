#include "common.h"
#include <stdarg.h>
#include "render/font.h"

INCLUDE_ASM("_Unknown/func_001DCA40", centertextf__5cFontffPCce);
#ifdef SKIP_ASM
void cFont::centertextf(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vcentertextf(x, y, format, args);
}
#endif
