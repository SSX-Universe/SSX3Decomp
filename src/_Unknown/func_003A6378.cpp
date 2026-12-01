#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A6378", setShadow__13cUITextScrollb);
#ifdef SKIP_ASM
void cUITextScroll::setShadow(bool shadow)
{
    mAttrTextScroll.mShadow = shadow != 0;
}
#endif
