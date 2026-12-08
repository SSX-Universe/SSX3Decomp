#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", _$_10cUIListBox);
#ifdef SKIP_ASM
cUIListBox::~cUIListBox()
{
    deleteAllEntries();
}
#endif

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", getType__10cUIListBox);
#ifdef SKIP_ASM
char cUIListBox::getType()
{
    return 0x12;
}
#endif

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", func_003A56A8);

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", hasShadow__C10cUIListBox);

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", setShadow__10cUIListBoxb);
#ifdef SKIP_ASM
void cUIListBox::setShadow(bool shadow)
{
    mAttrListBox.mShadow = shadow != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", getUseStaticColour__C10cUIListBox);

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", setUseStaticColour__10cUIListBoxb);
#ifdef SKIP_ASM
void cUIListBox::setUseStaticColour(bool use)
{
    mAttrListBox.mStaticColour = use ? 1 : 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", isWrapping__C10cUIListBox);
#ifdef SKIP_ASM
bool cUIListBox::isWrapping() const
{
    return isWrap();
}
#endif

INCLUDE_ASM("_Unknown/cUIListBox_3A5658", setWrapping__10cUIListBoxb);
#ifdef SKIP_ASM
void cUIListBox::setWrapping(bool wrap)
{
    setWrap(wrap != 0);
}
#endif
