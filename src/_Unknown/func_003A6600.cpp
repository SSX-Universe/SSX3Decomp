#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A6600", __Q213cUITextScroll15tAttrTextScroll);
#ifdef SKIP_ASM
// The attribute byte's constructor, out of line: clears the flag bits outside 0xC6.
cUITextScroll::tAttrTextScroll::tAttrTextScroll()
{
    mMode = kTextScroll;
    mShadow = 0;
    mUnicode = 0;
    mStaticColour = 0;
}
#endif
