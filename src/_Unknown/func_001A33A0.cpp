#include "common.h"
#include "fe/festatempcircuit.h"
#include "ui/uilistbox.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_001A33A0", onWidgetEvent__17cFEStateMPCircuitP8cUIThingUi);
#ifdef SKIP_ASM
// Event 9 comes from the circuit list box: play the frame named after the picked circuit.
void cFEStateMPCircuit::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5: {
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next != 0) {
            getEngine()->getStateStack()->push(next);
        }
        break;
    }
    case 6: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case 9: {
        unsigned int frame = mpScreen->getFrameByLabel(
            GetHashValue32(static_cast<cUIListBox*>(widget)->getCurrentAsciiText()));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        func_001A34A8();
        break;
    }
    }
}
#endif
