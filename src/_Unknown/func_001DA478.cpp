#include "common.h"
#include "fe/festatenethelppopup.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_001DA478", onWidgetEvent__20cFEStateNetHelpPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (event == 6) {
        getEngine()->getStateStack()->pop(1);
    }
}
#endif
