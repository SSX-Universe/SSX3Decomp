#include "common.h"
#include "fe/festateselectmultiplayermode.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("fe/festateselectmultiplayermode", __29cFEStateSelectMultiplayerModeP9cUIEngine);
#ifdef SKIP_ASM
cFEStateSelectMultiplayerMode::cFEStateSelectMultiplayerMode(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 0x16;
}
#endif

INCLUDE_ASM("fe/festateselectmultiplayermode", onCreateScreen__29cFEStateSelectMultiplayerMode);
#ifdef SKIP_ASM
void cFEStateSelectMultiplayerMode::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("86sel_multi"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festateselectmultiplayermode", onWidgetCreate__29cFEStateSelectMultiplayerModeP8cUIThing);
#ifdef SKIP_ASM
// Buttons "1" and "2" carry 0 and 1 as their misc data.
void cFEStateSelectMultiplayerMode::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(1);
    }
}
#endif

INCLUDE_ASM("fe/festateselectmultiplayermode", onWidgetEvent__29cFEStateSelectMultiplayerModeP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateSelectMultiplayerMode::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next != 0) {
            getEngine()->getStateStack()->push(next);
        }
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    }
}
#endif

INCLUDE_RODATA("fe/festateselectmultiplayermode", D_004613B8);

