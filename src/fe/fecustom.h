#ifndef FE_FECUSTOM_H
#define FE_FECUSTOM_H

#include "ui/uiengine.h"

// The game's implementation of the UI engine hooks (PSP layout). Only the members used by decompiled code
// are declared.
class cUIState;

class cFECustom : public cUICustomInterface {
public:
    cFECustom(cUIEngine* engine);
    unsigned char getPlayerCtrlMask(char userNum) const;
    void setPlayerCtrlMask(char userNum, unsigned char mask); // PSP name

    /* 0x8 */ unsigned char mCtrlMask[2];
    /* 0xC */ int Unknown0C; // set to 0x27 before the lodge loads a profile
    // Allocation size is 0x14. Told handleEvent(1) before cFEStateEventSelect pushes an event's state, so likely
    // the cFEStateTransition (event 1 plays its white transition).
    /* 0x10 */ cUIState* Unknown10;
};

#endif /* FE_FECUSTOM_H */
