#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText", setShadow__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setShadow(bool shadow)
{
    mAttrText.mShadow = shadow != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIText", setUnicode__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setUnicode(bool unicode)
{
    mAttrText.mUnicode = unicode != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIText", setUseStaticColour__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setUseStaticColour(bool use)
{
    mAttrText.mStaticColour = use != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIText", setUseDisabledColour__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setUseDisabledColour(bool use)
{
    mAttrText.mDisabledColour = use != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIText", setEllipses__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setEllipses(bool ellipses)
{
    mAttrText.mEllipses = ellipses != 0;
}
#endif
