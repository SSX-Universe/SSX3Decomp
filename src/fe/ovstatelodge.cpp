#include "common.h"
#include "fe/ovstatelodge.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uithing.h"

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__19cOVState_ENTERLODGE);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("98enterlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVStateManager::addPDATemplate();
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onGainFocus__19cOVState_ENTERLODGEP8cUIState);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onGainFocus(cUIState* pPrevState)
{
    cUIThing* pThing = mpScreen->getObjectByHashName(GetHashValue32("yes"));
    if (pThing) {
        pThing->setMiscData(0);
    }
    pThing = mpScreen->getObjectByHashName(GetHashValue32("no"));
    if (pThing) {
        pThing->setMiscData(1);
    }
    cUIState::onGainFocus(pPrevState);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onDestroyScreen__19cOVState_ENTERLODGE);

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__19cOVState_ENTERLODGEP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_ENTERLODGE::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    int result = 0x101;
    if (Event < 10) {
        if (Event < 8) {
            result = 0x101;
        } else {
            return 0x100;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__19cOVState_ENTERLODGEP8cUIThingUi);

