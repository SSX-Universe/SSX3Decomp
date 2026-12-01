#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A6338", setFontIndex__13cUITextScrollUc);
#ifdef SKIP_ASM
void cUITextScroll::setFontIndex(unsigned char font)
{
    mAttrTextScroll.mFont = font;
}
#endif
