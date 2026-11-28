#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText_setShadow", setShadow__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setShadow(bool shadow)
{
    mAttrText.mShadow = shadow != 0;
}
#endif
