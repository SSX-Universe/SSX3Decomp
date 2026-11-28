#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/cUIListBox_setUseStaticColour", setUseStaticColour__10cUIListBoxb);
#ifdef SKIP_ASM
void cUIListBox::setUseStaticColour(bool use)
{
    mAttrListBox.mStaticColour = use ? 1 : 0;
}
#endif
