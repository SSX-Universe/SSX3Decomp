#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIScreen_setFocus", setFocus__9cUIScreenb);
#ifdef SKIP_ASM
void cUIScreen::setFocus(bool focus)
{
    mAttrScreen.mFocused = focus != 0;
}
#endif
