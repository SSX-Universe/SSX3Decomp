#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIScreen_setVisible", setVisible__9cUIScreenb);
#ifdef SKIP_ASM
void cUIScreen::setVisible(bool visible)
{
    mRootGroup.mAttr.mVisible = visible != 0;
}
#endif
