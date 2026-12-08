#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cUIState", onCreateScreen__8cUIState);
#ifdef SKIP_ASM
void cUIState::onCreateScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onGainTransition__8cUIStateb);
#ifdef SKIP_ASM
bool cUIState::onGainTransition(bool)
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onInputBegin__8cUIStateP8cUIInput);
#ifdef SKIP_ASM
bool cUIState::onInputBegin(cUIInput *)
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onLoseTransition__8cUIState);
#ifdef SKIP_ASM
bool cUIState::onLoseTransition()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onLoseFocus__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::onLoseFocus(cUIState *) {}
#endif

INCLUDE_ASM("_Unknown/cUIState", onPreRender2D__8cUIState);
#ifdef SKIP_ASM
void cUIState::onPreRender2D() {}
#endif

INCLUDE_ASM("_Unknown/cUIState", onScreenEvent__8cUIStateP9cUIScreenUi);
#ifdef SKIP_ASM
bool cUIState::onScreenEvent(cUIScreen *, unsigned int)
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", setParentState__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::setParentState(cUIState* parentState)
{
    mpParentState = parentState;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", getParentState__8cUIState);
#ifdef SKIP_ASM
cUIState* cUIState::getParentState()
{
    return mpParentState;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", getScreen__8cUIState);
#ifdef SKIP_ASM
cUIScreen* cUIState::getScreen()
{
    return mpScreen;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", setUserNum__8cUIStatec);
#ifdef SKIP_ASM
void cUIState::setUserNum(char userNum)
{
    mUserNum = userNum;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", getUserNum__C8cUIState);
#ifdef SKIP_ASM
char cUIState::getUserNum() const
{
    return mUserNum;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onPopupEvent__8cUIStateP8cUIStateUi);
#ifdef SKIP_ASM
void cUIState::onPopupEvent(cUIState *, unsigned int) {}
#endif

INCLUDE_ASM("_Unknown/cUIState", onWidgetCreate__8cUIStateP8cUIThing);
#ifdef SKIP_ASM
void cUIState::onWidgetCreate(cUIThing *) {}
#endif

INCLUDE_ASM("_Unknown/cUIState", onWidgetEvent__8cUIStateP8cUIThingUi);
#ifdef SKIP_ASM
void cUIState::onWidgetEvent(cUIThing *, unsigned int) {}
#endif

INCLUDE_ASM("_Unknown/cUIState", onWidgetMenu__8cUIStateP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cUIState::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)
{
    return 0x101;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onWidgetPair__8cUIStateP7cUIPairUi);
#ifdef SKIP_ASM
int cUIState::onWidgetPair(cUIPair *, unsigned int)
{
    return 0x101;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", onWidgetListBox__8cUIStateP10cUIListBoxUi);
#ifdef SKIP_ASM
int cUIState::onWidgetListBox(cUIListBox *, unsigned int)
{
    return 0x101;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", getData__8cUIStatei);
#ifdef SKIP_ASM
void* cUIState::getData(int)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIState", handleEvent__8cUIStateiPv);
#ifdef SKIP_ASM
int cUIState::handleEvent(int, void *)
{
    return 0;
}
#endif
