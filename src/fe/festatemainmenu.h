#ifndef FE_FESTATEMAINMENU_H
#define FE_FESTATEMAINMENU_H
#pragma interface

#include "fe/festate.h"
#include "ui/uithing.h"

// The main menu state (a descriptive placeholder name; the PSP build has no symbols for it).
// Vtable at 0x0046B9E8.
class cFEStateMainMenu : public cFEState {
public:
    cFEStateMainMenu() {} // never called; only #pragma implementation emits it
    cFEStateMainMenu(cUIEngine* engine);
    virtual ~cFEStateMainMenu();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void onPreRender2D();

    // PSP names and layout. Size 0x58 (the allocation).
    /* 0x48 */ bool mGoToNextState;
    /* 0x4C */ cUIThing* mpSelectMultiModeWidget;
    /* 0x50 */ int mSaveCurrentCtrl;
    /* 0x54 */ char mHackCheatTotal;
    /* 0x55 */ char mNumOfCtrl; // the pads plugged in
};


// Out-of-line copies in inline/festatemainmenu_1DE6F0 (#pragma implementation).

inline cFEStateMainMenu::~cFEStateMainMenu()
{
}

#endif /* FE_FESTATEMAINMENU_H */
