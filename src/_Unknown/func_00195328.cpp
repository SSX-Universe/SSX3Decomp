#include "common.h"
#include "fe/festatemainmenu.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_00195328", onPopupEvent__16cFEStateMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
// Event 0x16 is the multiplayer popup closing: if it was accepted, carry on into multiplayer; either way show
// the menu's highlight, help and button widgets again.
void cFEStateMainMenu::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0x15:
        break;
    case 0x16:
        if (popup->getData(0)) {
            int ctrl = mSaveCurrentCtrl;
            mGoToNextState = true;
            mCurrentCtrl = ctrl;
            mpSelectMultiModeWidget->playKeyframerEvent(2);
            onWidgetEvent(mpSelectMultiModeWidget, 5);
        }
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("hl"));
        if (thing) {
            thing->setVisible(true);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("3 help multi"));
        if (thing) {
            thing->setVisible(true);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("btext5"));
        if (thing) {
            thing->setVisible(true);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("ps2sq"));
        if (thing) {
            thing->setVisible(true);
        }
        break;
    }
}
#endif
