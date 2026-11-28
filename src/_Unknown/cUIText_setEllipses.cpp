#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText_setEllipses", setEllipses__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setEllipses(bool ellipses)
{
    mAttrText.mEllipses = ellipses != 0;
}
#endif
