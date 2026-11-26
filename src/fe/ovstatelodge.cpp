#include "common.h"
#include "fe/ovstatelodge.h"

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__19cOVState_ENTERLODGE);

INCLUDE_ASM("fe/ovstatelodge", onGainFocus__19cOVState_ENTERLODGEP8cUIState);

INCLUDE_ASM("fe/ovstatelodge", onDestroyScreen__19cOVState_ENTERLODGE);

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__19cOVState_ENTERLODGEP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_ENTERLODGE::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    int result = 0x101;
    if (Event < 10) {
        if (Event < 8) {
            result = 0x101;
        } else {
            return 0x100;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__19cOVState_ENTERLODGEP8cUIThingUi);

