#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/cUIListBox_setShadow", setShadow__10cUIListBoxb);
#ifdef SKIP_ASM
void cUIListBox::setShadow(bool shadow)
{
    mAttrListBox.mShadow = shadow != 0;
}
#endif
