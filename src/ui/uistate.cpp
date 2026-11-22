#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uistate", onGainTransition__8cUIStateb);

INCLUDE_ASM("ui/uistate", onInputBegin__8cUIStateP8cUIInput);

INCLUDE_ASM("ui/uistate", onLoseTransition__8cUIState);

INCLUDE_ASM("ui/uistate", onLoseFocus__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::onLoseFocus(cUIState *) {}
#endif

INCLUDE_ASM("ui/uistate", onPreRender2D__8cUIState);
#ifdef SKIP_ASM
void cUIState::onPreRender2D() {}
#endif

INCLUDE_ASM("ui/uistate", onScreenEvent__8cUIStateP9cUIScreenUi);

INCLUDE_ASM("ui/uistate", func_003A5AE0);

INCLUDE_ASM("ui/uistate", func_003A5AE8);

INCLUDE_ASM("ui/uistate", func_003A5AF0);

INCLUDE_ASM("ui/uistate", func_003A5AF8);

INCLUDE_ASM("ui/uistate", func_003A5B00);

INCLUDE_ASM("ui/uistate", onPopupEvent__8cUIStateP8cUIStateUi);
#ifdef SKIP_ASM
void cUIState::onPopupEvent(cUIState *, unsigned int) {}
#endif

INCLUDE_ASM("ui/uistate", onWidgetCreate__8cUIStateP8cUIThing);
#ifdef SKIP_ASM
void cUIState::onWidgetCreate(cUIThing *) {}
#endif

INCLUDE_ASM("ui/uistate", onWidgetEvent__8cUIStateP8cUIThingUi);
#ifdef SKIP_ASM
void cUIState::onWidgetEvent(cUIThing *, unsigned int) {}
#endif

INCLUDE_ASM("ui/uistate", onWidgetMenu__8cUIStateP7cUIMenuUiUi);

INCLUDE_ASM("ui/uistate", onWidgetPair__8cUIStateP7cUIPairUi);

INCLUDE_ASM("ui/uistate", onWidgetListBox__8cUIStateP10cUIListBoxUi);

INCLUDE_ASM("ui/uistate", getData__8cUIStatei);

INCLUDE_ASM("ui/uistate", handleEvent__8cUIStateiPv);

