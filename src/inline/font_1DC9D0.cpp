// Out-of-line copies of the inlines in font.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DC990.
#include "common.h"
#include <stdarg.h>
#include "render/font.h"

INCLUDE_ASM("inline/font_1DC9D0", textf__5cFontffffPCce);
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

INCLUDE_ASM("inline/font_1DC9D0", centertextf__5cFontffPCce);
#ifdef SKIP_ASM
void cFont::centertextf(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vcentertextf(x, y, format, args);
}
#endif

INCLUDE_ASM("inline/font_1DC9D0", righttextf__5cFontffPCce);
#ifdef SKIP_ASM
void cFont::righttextf(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vrighttextf(x, y, format, args);
}
#endif
