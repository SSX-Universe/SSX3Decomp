#include "common.h"
#include "fe/festateprofileselect.h"
#include "argb.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_0018EB40", onWidgetEvent__21cFEStateProfileSelectP8cUIThingUi);
#ifdef SKIP_ASM
// Events 1 and 2 tint the widget (green, then white again); accepting tints it red and moves on.
void cFEStateProfileSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        widget->setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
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
    case cUIState::kONGAINFOCUS:
        widget->setColour(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
        break;
    case cUIState::kONLOSEFOCUS:
        widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        break;
    }
}
#endif
