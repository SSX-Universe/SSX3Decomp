#include "common.h"
#include "fe/festatemainmenu.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_00194DD0", onUpdate__16cFEStateMainMenu);
#ifdef SKIP_ASM
// Counts the pads plugged in; with fewer than two, the menu moves off item 2.
void cFEStateMainMenu::onUpdate()
{
    cUIState::onUpdate();
    cUIInput* input = getEngine()->mpInput;
    mNumOfCtrl = 0;
    for (int i = 0; i < 2; i++) {
        input->setPadNum(i);
        if (input->isActive()) {
            mNumOfCtrl++;
        }
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu && menu->mScrollItemCurrent == 2 && mNumOfCtrl < 2) {
        menu->setSelectedByIndex(1);
    }
}
#endif
