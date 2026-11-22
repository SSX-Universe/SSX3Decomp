#include "common.h"
#include "fe/festatetitle.h"

INCLUDE_ASM("fe/festatetitle", cFEStateTitle_onCreateScreen);

INCLUDE_ASM("fe/festatetitle", onGainTransition__13cFEStateTitleb);

INCLUDE_ASM("fe/festatetitle", onUpdate__13cFEStateTitle);

INCLUDE_ASM("fe/festatetitle", onPopupEvent__13cFEStateTitleP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateTitle::onPopupEvent(cUIState *, unsigned int)
{
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetCreate__13cFEStateTitleP8cUIThing);

INCLUDE_ASM("fe/festatetitle", onWidgetEvent__13cFEStateTitleP8cUIThingUi);

INCLUDE_ASM("fe/festatetitle", onWidgetMenu__13cFEStateTitleP7cUIMenuUiUi);

