#include "common.h"
#include "fe/ovstatemission.h"

INCLUDE_ASM("fe/ovstatemission", onWidgetCreate__27cOVState_BIGCHALLENGE_STARTP8cUIThing);

INCLUDE_ASM("fe/ovstatemission", func_001F7548);

INCLUDE_ASM("fe/ovstatemission", onWidgetMenu__27cOVState_BIGCHALLENGE_STARTP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_BIGCHALLENGE_START::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == 6) {
        return 0x101;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetEvent__27cOVState_BIGCHALLENGE_STARTP8cUIThingUi);

