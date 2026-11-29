#ifndef FE_FESTATERULESELECT_H
#define FE_FESTATERULESELECT_H

#include "common.h"
#include "fe/festate.h"
#include "fe/festatenetbase.h"

class cUIMenu;
class cUIGroup;
class cUIListBox;

// One player's menu on the bragging rights screen (PSP layout). Size 0x34.
class cBraggingRightsMenu {
public:
    cBraggingRightsMenu();
    // PSP names. setConfirmed also makes the list boxes static.
    void setConfirmed(bool confirmed);
    int findListBoxP(cUIListBox* listBox);
    bool isItemEnable(int item);
    void setEnableFlag(int flag);

    /* 0x00 */ cUIMenu* mpPlayerMenu;
    /* 0x04 */ cUIGroup* mpGroup;
    /* 0x08 */ cUIListBox* mpListBox[8];
    /* 0x28 */ bool mbConfirmed;
    /* 0x2C */ int mcItemEnableFlag;
    // vtable pointer at 0x30
    virtual ~cBraggingRightsMenu();
};

// 1 on the online path (see cFEStateNet::fePathIsOnline).
extern int D_004A1A70;

// The bragging rights screen. Only what decompiled code uses is declared.
class cFEStateBraggingRights : public cFEStateNet {
public:
    cFEStateBraggingRights(cUIEngine* engine);
    virtual bool onGainTransition(bool gained);
    virtual void onRender2D();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int handleEvent(int event, void* data);
    // Unnamed (see docs/unnamed_symbols.md): handles the events of popup 0x838 on the online path.
    void func_00194440(cUIState* state, unsigned int event);

    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x6D0 */ cBraggingRightsMenu mMenuCtrl[2]; // PSP 0x48
    /* 0x738 */ int Unknown738;
};

// The rule selection screen (PSP and July 17 class name). Only what decompiled code uses is declared.
class cFEStateRuleSelect : public cFEState {
public:
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
};

#endif /* FE_FESTATERULESELECT_H */
