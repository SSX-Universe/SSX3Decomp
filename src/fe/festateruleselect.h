#ifndef FE_FESTATERULESELECT_H
#define FE_FESTATERULESELECT_H

#include "common.h"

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

#endif /* FE_FESTATERULESELECT_H */
