#include "common.h"
#include "fe/ovstatetrophy.h"
#include "argb.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_0020E9A0", onWidgetEvent__14cOVStateTrophyP8cUIThingUi);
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
