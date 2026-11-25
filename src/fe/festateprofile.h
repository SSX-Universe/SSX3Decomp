#ifndef FE_FESTATEPROFILE_H
#define FE_FESTATEPROFILE_H

#include "common.h"

// The profile load screen. Only the members used by decompiled code are declared. displayStatus overrides
// cFEMemCard::displayStatus (vtable offset 0xD4); the virtual functions are not declared yet.
class cFEStateProfileLoad {
public:
    void displayStatus();
    void displayOn();
    void displayOff();

    /* 0x000 */ char Unknown000[0x214];
    /* 0x214 */ int mScreenStatus; // cFEMemCard member (PSP 0x150)
};

#endif /* FE_FESTATEPROFILE_H */
