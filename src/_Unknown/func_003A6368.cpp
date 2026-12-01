#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A6368", isUnicode__C13cUITextScroll);
#ifdef SKIP_ASM
bool cUITextScroll::isUnicode() const
{
    return mAttrTextScroll.mUnicode;
}
#endif
