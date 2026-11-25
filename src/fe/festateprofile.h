#ifndef FE_FESTATEPROFILE_H
#define FE_FESTATEPROFILE_H

#include "common.h"
#include "ui/uistate.h"

// The profile load screen. Only the members used by decompiled code are declared. displayStatus overrides
// cFEMemCard::displayStatus (vtable offset 0xD4), which isn't declared yet. The PSP build derives it from
// cFEMemCard (a cUIState); until that chain is declared it derives from cUIState directly.
class cFEStateProfileLoad : public cUIState {
public:
    virtual ~cFEStateProfileLoad();
    virtual void onRender2D();

    void displayStatus();
    void displayOn();
    void displayOff();

    /* 0x048 */ char Unknown048[0x1CC];
    /* 0x214 */ int mScreenStatus; // cFEMemCard member (PSP 0x150)
};

#endif /* FE_FESTATEPROFILE_H */
