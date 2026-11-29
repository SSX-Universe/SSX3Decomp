#ifndef FE_FESTATENETCREATE_H
#define FE_FESTATENETCREATE_H

#include "common.h"
#include "fe/festatenetbase.h"

// The online main menu (allocation tag "cFEStateOnlineMainMenu", 0x6D0 bytes: the base's size). Only what decompiled
// code uses is declared.
class cFEStateOnlineMainMenu : public cUnknownFEStateNet {
public:
    cFEStateOnlineMainMenu(cUIEngine* engine);
};

// The lobby menu (allocation tag "cFEStateLobbyMenu", 0xB84 bytes). Only what decompiled code uses is declared.
class cFEStateLobbyMenu : public cUnknownFEStateNet {
public:
    cFEStateLobbyMenu(cUIEngine* engine);
    virtual void updateSkip();

    /* 0x6D0 */ char Unknown6D0[0x4B4];
};

#endif /* FE_FESTATENETCREATE_H */
