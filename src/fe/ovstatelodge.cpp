#include "common.h"
#include "fe/ovstatelodge.h"
#include "ui/uistatestack.h"
#include "fe/fereal.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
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
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onDestroyScreen()
{
    mRestoreCutSceneMode = false;
    cOVState::onDestroyScreen();
}
#endif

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
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5:
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        switch (widget->getMiscData()) {
        case 0:
            cRealFE::setStartState(0x27);
            SSXApp->getGame()->exit(false);
            break;
        case 1:
            mRemovePDA = true;
            getEngine()->getStateStack()->pop(1);
            break;
        }
        break;
    case 6:
        mRemovePDA = true;
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        getEngine()->getStateStack()->pop(1);
        break;
    }
}
#endif

