#include "common.h"
#include "bx/hashname.h"
#include "fe/ovstatetrophy.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "argb.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("fe/ovstatetrophy", onCreateScreen__14cOVStateTrophy);
#ifdef SKIP_ASM
void cOVStateTrophy::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("34trophy"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_RODATA("fe/ovstatetrophy", D_00471CD8);

INCLUDE_ASM("fe/ovstatetrophy", onWidgetEvent__14cOVStateTrophyP8cUIThingUi);
#ifdef SKIP_ASM
// Accepting whitens the widget and moves on (only from button 1); cancelling goes back.
void cOVStateTrophy::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        widget->setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        cUIState* next = 0;
        if (widget->getMiscData() == 1) {
            next = getEngine()->getCustomInterface()->getNextState(this, 1);
        }
        getEngine()->getStateStack()->push(next);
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
