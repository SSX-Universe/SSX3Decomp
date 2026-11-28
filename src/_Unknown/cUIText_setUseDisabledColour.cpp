#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText_setUseDisabledColour", setUseDisabledColour__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setUseDisabledColour(bool use)
{
    mAttrText.mDisabledColour = use != 0;
}
#endif
