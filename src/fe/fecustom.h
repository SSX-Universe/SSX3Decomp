#ifndef FE_FECUSTOM_H
#define FE_FECUSTOM_H

#include "ui/uiengine.h"

// The game's implementation of the UI engine hooks (PSP layout). Only the members used by decompiled code
// are declared.
class cFECustom : public cUICustomInterface {
public:
    unsigned char getPlayerCtrlMask(char userNum) const;
    void setPlayerCtrlMask(char userNum, unsigned char mask); // PSP name

    /* 0x8 */ unsigned char mCtrlMask[2];
    /* 0xC */ int Unknown0C; // set to 0x27 before the lodge loads a profile
};

#endif /* FE_FECUSTOM_H */
