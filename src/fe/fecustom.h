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
    virtual bool onScreenEvent(cUIScreen* screen, unsigned int event);

    /* 0x8 */ unsigned char mCtrlMask[2];
    /* 0xC */ int Unknown0C; // set to 0x27 before the lodge loads a profile
    // Allocation size is 0x14. The cFEStateTransition the constructor creates (descriptive name).
    /* 0x10 */ cUIState* mpTransition;
};

#endif /* FE_FECUSTOM_H */
