#include "common.h"
#include "ui/uistate.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIState_onGainFocus", onGainFocus__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::onGainFocus(cUIState*)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        onMenuGainFocus(&screen->mRootGroup);
    }
}
#endif
