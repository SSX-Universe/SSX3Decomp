#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText_setUseStaticColour", setUseStaticColour__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setUseStaticColour(bool use)
{
    mAttrText.mStaticColour = use != 0;
}
#endif
