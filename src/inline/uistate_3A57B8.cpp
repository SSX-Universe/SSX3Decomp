// Out-of-line copies of the inlines in ui/uistate.h (see src/inline/README.md). In retail they follow
// inline/uilistbox_3A55D8. The default constructor stays asm.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uistate.h"
#endif
#include "ui/uistate.h"

INCLUDE_ASM("inline/uistate_3A57B8", __8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setHashName__8cUIStateUi);

INCLUDE_ASM("inline/uistate_3A57B8", getHashName__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", getEngine__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setCurrentCtrl__8cUIStatec);

INCLUDE_ASM("inline/uistate_3A57B8", getCurrentCtrl__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setAllCtrlBits__8cUIStatec);

INCLUDE_ASM("inline/uistate_3A57B8", getCtrlBitMask__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", getMiscData__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setMiscData__8cUIStateUi);

INCLUDE_ASM("inline/uistate_3A57B8", getMode__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setMode__8cUIStateUc);

INCLUDE_ASM("inline/uistate_3A57B8", isFirstTime__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setFirstTime__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", isEnabled__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setEnabled__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", isPushCheck__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setPushCheck__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", isPopFloor__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setPopFloor__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", isExplicit__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setExplicit__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", isPendingDelete__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setPendingDelete__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", hasPopup__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", getPopupCount__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setPopupCount__8cUIStateUc);

INCLUDE_ASM("inline/uistate_3A57B8", incrementPopup__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", decrementPopup__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", isPopup__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setPopup__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", isVisible__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setVisible__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", onCreateScreen__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", onGainTransition__8cUIStateb);

INCLUDE_ASM("inline/uistate_3A57B8", onInputBegin__8cUIStateP8cUIInput);

INCLUDE_ASM("inline/uistate_3A57B8", onLoseTransition__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", onLoseFocus__8cUIStateP8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", onPreRender2D__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", onScreenEvent__8cUIStateP9cUIScreenUi);

INCLUDE_ASM("inline/uistate_3A57B8", setParentState__8cUIStateP8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", getParentState__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", getScreen__8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", setUserNum__8cUIStatec);

INCLUDE_ASM("inline/uistate_3A57B8", getUserNum__C8cUIState);

INCLUDE_ASM("inline/uistate_3A57B8", onPopupEvent__8cUIStateP8cUIStateUi);

INCLUDE_ASM("inline/uistate_3A57B8", onWidgetCreate__8cUIStateP8cUIThing);

INCLUDE_ASM("inline/uistate_3A57B8", onWidgetEvent__8cUIStateP8cUIThingUi);

INCLUDE_ASM("inline/uistate_3A57B8", onWidgetMenu__8cUIStateP7cUIMenuUiUi);

INCLUDE_ASM("inline/uistate_3A57B8", onWidgetPair__8cUIStateP7cUIPairUi);

INCLUDE_ASM("inline/uistate_3A57B8", onWidgetListBox__8cUIStateP10cUIListBoxUi);

INCLUDE_ASM("inline/uistate_3A57B8", getData__8cUIStatei);

INCLUDE_ASM("inline/uistate_3A57B8", handleEvent__8cUIStateiPv);
