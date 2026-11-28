#include "common.h"
#include "ui/uistate.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIState_addScreen", addScreen__8cUIStateP9cUIScreen);
#ifdef SKIP_ASM
void cUIState::addScreen(cUIScreen* screen)
{
    mScreens.addToEnd(screen);
}
#endif
