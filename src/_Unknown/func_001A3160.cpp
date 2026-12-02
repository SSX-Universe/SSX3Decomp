#include "common.h"
#include "fe/festateselectmultiplayermode.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_001A3160", onWidgetEvent__29cFEStateSelectMultiplayerModeP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateSelectMultiplayerMode::onWidgetEvent(cUIThing* widget, unsigned int event)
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
    }
}
#endif
