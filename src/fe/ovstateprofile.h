#ifndef FE_OVSTATEPROFILE_H
#define FE_OVSTATEPROFILE_H

#include "common.h"
#include "fe/fememcard.h"

// The profile overlay. Only the members used by decompiled code are declared. displayStatus overrides
// cFEMemCard::displayStatus (vtable offset 0xD4); the virtual functions are not declared yet.
class cOVState_PROFILE : public cFEMemCard {
public:
    void onCreateScreen();
    void initGeneral();
    void displayStatus();
    void displayOn();
    void displayOff();

    /* 0x22C */ bool mIsOn;
};

#endif /* FE_OVSTATEPROFILE_H */
