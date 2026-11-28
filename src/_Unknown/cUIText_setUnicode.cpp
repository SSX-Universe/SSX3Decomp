#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText_setUnicode", setUnicode__7cUITextb);
#ifdef SKIP_ASM
void cUIText::setUnicode(bool unicode)
{
    mAttrText.mUnicode = unicode != 0;
}
#endif
