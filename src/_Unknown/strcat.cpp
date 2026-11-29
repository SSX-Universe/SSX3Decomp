#include "common.h"
#include "fe/textpictline.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/strcat", makeTextPictLine__FP13tTextPictLinePCcP5cFontRC8t2Vector);
#ifdef SKIP_ASM
// The narrow-string overload: the text is widened as it is copied.
void makeTextPictLine(tTextPictLine* line, const char* text, cFont* font, const t2Vector& fontScale)
{
    strcpy(line->text, text);
    line->pFont = font;
    line->fontScaleBase = fontScale;
    splitTextPictLine(line);
}
#endif
