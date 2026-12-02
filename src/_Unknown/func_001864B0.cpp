#include "common.h"
#include "fe/festatecredits.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_001864B0", onWidgetEvent__17cFEOptionsCreditsP8cUIThingUi);
#ifdef SKIP_ASM
void cFEOptionsCredits::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    if (event == 6) {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, 0x24);
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
    }
}
#endif
