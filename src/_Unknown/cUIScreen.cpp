#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIScreen", getHashName__C9cUIScreen);
#ifdef SKIP_ASM
unsigned int cUIScreen::getHashName() const
{
    return mpScreenHeader->mHashID;
}
#endif

INCLUDE_ASM("_Unknown/cUIScreen", func_003A5CA8);

INCLUDE_ASM("_Unknown/cUIScreen", func_003A5CC0);

INCLUDE_ASM("_Unknown/cUIScreen", setFocus__9cUIScreenb);
#ifdef SKIP_ASM
void cUIScreen::setFocus(bool focus)
{
    mAttrScreen.mFocused = focus != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIScreen", func_003A5CF0);

INCLUDE_ASM("_Unknown/cUIScreen", getRootGroup__9cUIScreen);
#ifdef SKIP_ASM
cUIGroup* cUIScreen::getRootGroup()
{
    return &mRootGroup;
}
#endif

INCLUDE_ASM("_Unknown/cUIScreen", setVisible__9cUIScreenb);
#ifdef SKIP_ASM
void cUIScreen::setVisible(bool visible)
{
    mRootGroup.mAttr.mVisible = visible != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIScreen", isVisible__C9cUIScreen);
#ifdef SKIP_ASM
bool cUIScreen::isVisible() const
{
    return mRootGroup.isVisible();
}
#endif
