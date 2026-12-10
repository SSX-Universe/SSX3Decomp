#ifndef FE_FEPOPUPMULTIPLAYERMODE_H
#define FE_FEPOPUPMULTIPLAYERMODE_H

#pragma interface

#include "ui/uistate.h"

// The popup that picks the multiplayer mode. Only the parts used by decompiled code are declared.
class cFEPopupSelectMultiplayerMode : public cUIState {
public:
    cFEPopupSelectMultiplayerMode(cUIEngine* engine, cUIState* parent) : cUIState(engine, parent) { mMultiMode = 0; }
    virtual ~cFEPopupSelectMultiplayerMode();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void* getData(int);
    virtual bool onLoseTransition();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);

    /* 0x48 */ char mMultiMode;
};


// Out-of-line copies in inline/fepopupmultiplayermode_1E02D0 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uimenu.h"
#include "ui/uithing.h"
#include "ui/uistatestack.h"

extern int gMultiplayerMode; // the multiplayer mode picked (see docs/unnamed_symbols.md)

inline cFEPopupSelectMultiplayerMode::~cFEPopupSelectMultiplayerMode()
{
}

inline void cFEPopupSelectMultiplayerMode::onCreateScreen()
{
    setHashName(GetHashValue32("86multiplayermode"));
    mpScreen = getEngine()->addScreenByHashName(this, getHashName(), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}

// Makes the menu a horizontal wrapping one showing both modes, and gives each entry its mode number.
inline void cFEPopupSelectMultiplayerMode::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("menu0000")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        menu->setOrientation(cUIThing::kORIENTATION_VERTICAL);
        menu->setScrollableMenu(2);
        menu->setWrap(true);
    } else if (widget->getHashName() == GetHashValue32("0")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(1);
    }
}

// Accepting picks the mode from the button's misc data; cancelling leaves it.
inline void cFEPopupSelectMultiplayerMode::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        mMultiMode = 1;
        gMultiplayerMode = widget->getMiscData() != 0;
        getEngine()->getStateStack()->pop(1);
        break;
    case cUIState::kONPREV:
        mMultiMode = 0;
        getEngine()->getStateStack()->pop(1);
        break;
    }
}

// Messages 2 and 3 move the selection (2 falls through into 3, as in the retail code).
inline int cFEPopupSelectMultiplayerMode::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kSCROLLUP:
        menu->setSelectedByIndex(index - 1);
    case cUIMenu::kSCROLLDOWN:
        menu->setSelectedByIndex(index + 1);
        break;
    case cUIMenu::kONNEXT:
    case cUIMenu::kONPREVIOUS:
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDODEFAULT;
}

// Returns the chosen mode (PSP: mMultiMode) as the data pointer.
inline void* cFEPopupSelectMultiplayerMode::getData(int) {
    return reinterpret_cast<void*>(static_cast<int>(mMultiMode));
}

inline bool cFEPopupSelectMultiplayerMode::onGainTransition(bool gained)
{
    return true;
}

inline bool cFEPopupSelectMultiplayerMode::onLoseTransition()
{
    return true;
}
#endif

#endif /* FE_FEPOPUPMULTIPLAYERMODE_H */
