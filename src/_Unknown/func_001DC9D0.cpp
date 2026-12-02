#include "common.h"
#include <stdarg.h>
#include "render/font.h"

INCLUDE_ASM("_Unknown/func_001DC9D0", textf__5cFontffffPCce);
#ifdef SKIP_ASM
// textf at a scale relative to the font's base scale.
void cFont::textf(float x, float y, float scaleX, float scaleY, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    Scale.x = BaseScale.x * scaleX;
    Scale.y = BaseScale.y * scaleY;
    vtextf(x, y, format, args);
    Scale = BaseScale;
}
#endif
