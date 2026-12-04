#include "common.h"
#include "fe/festateoptions.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_001DEAA8", onWidgetEvent__19cFEPopupOptionResetP8cUIThingUi);
#ifdef SKIP_ASM
// "yes" accepts the reset and "no" refuses it; either closes the popup.
void cFEPopupOptionReset::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == 5) {
        if (widget->getHashName() == GetHashValue32("yes")) {
            mAccept = 1;
            getEngine()->getStateStack()->pop(1);
        } else if (widget->getHashName() == GetHashValue32("no")) {
            mAccept = 0;
            getEngine()->getStateStack()->pop(1);
        }
    }
}
#endif
