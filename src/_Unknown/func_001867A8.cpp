#include "common.h"
#include "fe/festateeventselect.h"
#include "fe/fecustom.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "bx/hashname.h"

extern int D_004A1A70; // 1 on the online path (see docs/unnamed_symbols.md)

INCLUDE_ASM("_Unknown/func_001867A8", onWidgetEvent__19cFEStateEventSelectP8cUIThingUi);
#ifdef SKIP_ASM
// Accepting or cancelling once the map is done with it: online, the screen plays out and pops; otherwise the
// next (or previous) state is pushed behind the transition.
void cFEStateEventSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (event == 5) {
        if (1 != mMap.onWidgetEvent(widget, 5)) {
            return;
        }
        bool online = D_004A1A70 == 1;
        if (online) {
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            getEngine()->getStateStack()->pop(1);
        } else {
            cUIState* state = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
            if (state) {
                cUIState* transition = static_cast<cFECustom*>(getEngine()->getCustomInterface())->mpTransition;
                if (transition) {
                    transition->handleEvent(1, 0);
                }
                unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                getEngine()->getStateStack()->push(state);
            }
        }
    } else if (event == 6) {
        if (1 != mMap.onWidgetEvent(widget, 6)) {
            return;
        }
        bool online = D_004A1A70 == 1;
        if (online) {
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            getEngine()->getStateStack()->pop(1);
        } else {
            cUIState* state = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (state) {
                cUIState* transition = static_cast<cFECustom*>(getEngine()->getCustomInterface())->mpTransition;
                if (transition) {
                    transition->handleEvent(1, 0);
                }
                unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                getEngine()->getStateStack()->push(state);
            }
        }
    } else {
        mMap.onWidgetEvent(widget, event);
    }
}
#endif
