// Out-of-line copies of the inlines in fepopupmultiplayermode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001E02C8.
#include "common.h"
#include "fe/fepopupmultiplayermode.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uimenu.h"
#include "ui/uithing.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", _$_29cFEPopupSelectMultiplayerMode);
#ifdef SKIP_ASM
cFEPopupSelectMultiplayerMode::~cFEPopupSelectMultiplayerMode()
{
}
#endif

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", onCreateScreen__29cFEPopupSelectMultiplayerMode);
#ifdef SKIP_ASM
void cFEPopupSelectMultiplayerMode::onCreateScreen()
{
    setHashName(GetHashValue32("86multiplayermode"));
    mpScreen = getEngine()->addScreenByHashName(this, getHashName(), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", onWidgetCreate__29cFEPopupSelectMultiplayerModeP8cUIThing);
#ifdef SKIP_ASM
// Makes the menu a horizontal wrapping one showing both modes, and gives each entry its mode number.
void cFEPopupSelectMultiplayerMode::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("menu0000")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        menu->setOrientation(cUIThing::kOrientation_Vertical);
        menu->setScrollableMenu(2);
        menu->setWrap(true);
    } else if (widget->getHashName() == GetHashValue32("0")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(1);
    }
}
#endif

extern int D_004A19D4; // the multiplayer mode picked (see docs/unnamed_symbols.md)

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", onWidgetEvent__29cFEPopupSelectMultiplayerModeP8cUIThingUi);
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

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", onWidgetMenu__29cFEPopupSelectMultiplayerModeP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Messages 2 and 3 move the selection (2 falls through into 3, as in the retail code).
int cFEPopupSelectMultiplayerMode::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 2:
        menu->setSelectedByIndex(index - 1);
    case 3:
        menu->setSelectedByIndex(index + 1);
        break;
    case 6:
    case 7:
        return 0x101;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", getData__29cFEPopupSelectMultiplayerModei);
#ifdef SKIP_ASM
// Returns the chosen mode (PSP: mMultiMode) as the data pointer.
void* cFEPopupSelectMultiplayerMode::getData(int) {
    return reinterpret_cast<void*>(static_cast<int>(mMultiMode));
}
#endif

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", onGainTransition__29cFEPopupSelectMultiplayerModeb);
#ifdef SKIP_ASM
bool cFEPopupSelectMultiplayerMode::onGainTransition(bool gained)
{
    return true;
}
#endif

INCLUDE_ASM("inline/fepopupmultiplayermode_1E02D0", onLoseTransition__29cFEPopupSelectMultiplayerMode);
#ifdef SKIP_ASM
bool cFEPopupSelectMultiplayerMode::onLoseTransition()
{
    return true;
}
#endif
