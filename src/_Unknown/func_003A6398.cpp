#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A6398", setUnicode__13cUITextScrollb);
#ifdef SKIP_ASM
void cUITextScroll::setUnicode(bool unicode)
{
    mAttrTextScroll.mUnicode = unicode != 0;
}
#endif
