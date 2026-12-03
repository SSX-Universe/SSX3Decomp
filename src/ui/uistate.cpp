#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uistate", onCreateScreen__8cUIState);
#ifdef SKIP_ASM
void cUIState::onCreateScreen()
{
}
#endif

INCLUDE_ASM("ui/uistate", onGainTransition__8cUIStateb);
#ifdef SKIP_ASM
bool cUIState::onGainTransition(bool)
{
    return false;
}
#endif

INCLUDE_ASM("ui/uistate", onInputBegin__8cUIStateP8cUIInput);
#ifdef SKIP_ASM
bool cUIState::onInputBegin(cUIInput *)
{
    return false;
}
#endif

INCLUDE_ASM("ui/uistate", onLoseTransition__8cUIState);
#ifdef SKIP_ASM
bool cUIState::onLoseTransition()
{
    return false;
}
#endif

INCLUDE_ASM("ui/uistate", onLoseFocus__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::onLoseFocus(cUIState *) {}
#endif

INCLUDE_ASM("ui/uistate", onPreRender2D__8cUIState);
#ifdef SKIP_ASM
void cUIState::onPreRender2D() {}
#endif

INCLUDE_ASM("ui/uistate", onScreenEvent__8cUIStateP9cUIScreenUi);
#ifdef SKIP_ASM
bool cUIState::onScreenEvent(cUIScreen *, unsigned int)
{
    return false;
}
#endif

INCLUDE_ASM("ui/uistate", setParentState__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::setParentState(cUIState* parentState)
{
    mpParentState = parentState;
}
#endif

INCLUDE_ASM("ui/uistate", getParentState__8cUIState);
#ifdef SKIP_ASM
cUIState* cUIState::getParentState()
{
    return mpParentState;
}
#endif

INCLUDE_ASM("ui/uistate", getScreen__8cUIState);
#ifdef SKIP_ASM
cUIScreen* cUIState::getScreen()
{
    return mpScreen;
}
#endif

INCLUDE_ASM("ui/uistate", setUserNum__8cUIStatec);
#ifdef SKIP_ASM
void cUIState::setUserNum(char userNum)
{
    mUserNum = userNum;
}
#endif

INCLUDE_ASM("ui/uistate", getUserNum__C8cUIState);
#ifdef SKIP_ASM
char cUIState::getUserNum() const
{
    return mUserNum;
}
#endif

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
#ifdef SKIP_ASM
int cUIState::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)
{
    return 0x101;
}
#endif

INCLUDE_ASM("ui/uistate", onWidgetPair__8cUIStateP7cUIPairUi);
#ifdef SKIP_ASM
int cUIState::onWidgetPair(cUIPair *, unsigned int)
{
    return 0x101;
}
#endif

INCLUDE_ASM("ui/uistate", onWidgetListBox__8cUIStateP10cUIListBoxUi);
#ifdef SKIP_ASM
int cUIState::onWidgetListBox(cUIListBox *, unsigned int)
{
    return 0x101;
}
#endif

INCLUDE_ASM("ui/uistate", getData__8cUIStatei);
#ifdef SKIP_ASM
void* cUIState::getData(int)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uistate", handleEvent__8cUIStateiPv);
#ifdef SKIP_ASM
int cUIState::handleEvent(int, void *)
{
    return 0;
}
#endif

