#include "common.h"
#include <stdarg.h>
#include "render/font.h"

INCLUDE_ASM("_Unknown/func_001DCA80", righttextf__5cFontffPCce);
#ifdef SKIP_ASM
void cFont::righttextf(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vrighttextf(x, y, format, args);
}
#endif
