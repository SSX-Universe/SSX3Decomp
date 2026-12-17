#include "common.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "fe/festate.h"
#include "fe/feflowstate.h"

INCLUDE_ASM("fe/festatedebug", onGainFocus__8cFEStateP8cUIState);
#ifdef SKIP_ASM
// Restores the selected item of the state's menu.
void cFEState::onGainFocus(cUIState* pPrevState)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        cUIMenu* menu = static_cast<cUIMenu*>(screen->getObjectByHashName(GetHashValue32("Menu")));
        if (menu != 0) {
            menu->setSelectedByIndex(gFlowState.getValue(getHashName()));
        }
    }
    cUIState::onGainFocus(pPrevState);
}
#endif

INCLUDE_ASM("fe/festatedebug", onLoseFocus__8cFEStateP8cUIState);
#ifdef SKIP_ASM
// Remembers which item of the state's menu was selected.
void cFEState::onLoseFocus(cUIState* pNextState)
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

