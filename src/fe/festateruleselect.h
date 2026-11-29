#ifndef FE_FESTATERULESELECT_H
#define FE_FESTATERULESELECT_H

#include "common.h"
#include "fe/festate.h"

class cUIMenu;
class cUIGroup;
class cUIListBox;

// One player's menu on the bragging rights screen (PSP layout). Size 0x34.
class cBraggingRightsMenu {
public:
    /* 0x00 */ cUIMenu* mpPlayerMenu;
    /* 0x04 */ cUIGroup* mpGroup;
    /* 0x08 */ cUIListBox* mpListBox[8];
    /* 0x28 */ bool mbConfirmed;
    /* 0x2C */ int mcItemEnableFlag;
    // vtable pointer at 0x30
    virtual ~cBraggingRightsMenu();
};

// The bragging rights screen. Only what decompiled code uses is declared.
class cFEStateBraggingRights : public cFEState {
public:
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x048 */ char Unknown48[0x6D0 - 0x48];
    /* 0x6D0 */ cBraggingRightsMenu mMenuCtrl[2]; // PSP 0x48
};

#endif /* FE_FESTATERULESELECT_H */
