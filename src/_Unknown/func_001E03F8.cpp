#include "common.h"
#include "fe/fepopupmultiplayermode.h"
#include "ui/uithing.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uiscreen.h"

extern int D_004A19D4; // the multiplayer mode picked (see docs/unnamed_symbols.md)

INCLUDE_ASM("_Unknown/func_001E03F8", onWidgetEvent__29cFEPopupSelectMultiplayerModeP8cUIThingUi);
#ifdef SKIP_ASM
// Accepting picks the mode from the button's misc data; cancelling leaves it.
void cFEPopupSelectMultiplayerMode::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 5:
        mMultiMode = 1;
        D_004A19D4 = widget->getMiscData() != 0;
        getEngine()->getStateStack()->pop(1);
        break;
    case 6:
        mMultiMode = 0;
        getEngine()->getStateStack()->pop(1);
        break;
    }
}
#endif
