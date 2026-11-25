#include "common.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "fe/festate.h"
#include "fe/feflowstate.h"

INCLUDE_ASM("fe/festatedebug", onGainFocus__8cFEStateP8cUIState);

INCLUDE_ASM("fe/festatedebug", onLoseFocus__8cFEStateP8cUIState);
#ifdef SKIP_ASM
// Remembers which item of the state's menu was selected.
void cFEState::onLoseFocus(cUIState* state)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        cUIMenu* menu = static_cast<cUIMenu*>(screen->getObjectByHashName(GetHashValue32("Menu")));
        if (menu != 0) {
            gFlowState.setValue(getHashName(), menu->getSelectedIndex());
        }
    }
}
#endif

