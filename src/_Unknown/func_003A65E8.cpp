#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/func_003A65E8", __Q27cUIText9tAttrText);
#ifdef SKIP_ASM
// The attribute byte's constructor, out of line: sets bit 2 (shadow) and clears the other flags.
cUIText::tAttrText::tAttrText()
{
    mShadow = 1;
    mUnicode = 0;
    mStaticColour = 0;
    mDisabledColour = 0;
    mEllipses = 0;
}
#endif
