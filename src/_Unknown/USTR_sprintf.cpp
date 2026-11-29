#include "common.h"
#include "fe/textpictline.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/USTR_sprintf", makeTextPictLine__FP13tTextPictLinePCUsP5cFontRC8t2Vector);
#ifdef SKIP_ASM
void makeTextPictLine(tTextPictLine* line, const unsigned short* text, cFont* font, const t2Vector& fontScale) {
    strcpy(line->text, text);
    line->pFont = font;
    line->fontScaleBase = fontScale;
    splitTextPictLine(line);
}
#endif
