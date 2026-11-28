#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cUIState_onDestroyScreen", onDestroyScreen__8cUIState);
#ifdef SKIP_ASM
void cUIState::onDestroyScreen()
{
    mScreens.destroyList();
}
#endif
