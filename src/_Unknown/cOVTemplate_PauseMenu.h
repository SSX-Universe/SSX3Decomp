#ifndef COVTEMPLATE_PAUSEMENU_H
#define COVTEMPLATE_PAUSEMENU_H

#include "common.h"

class cUIState;
class cUIInput;

class cOVTemplate_PauseMenu {
public:
    void onLoseFocus(cUIState *);
    bool onInputBegin(cUIInput* pInput);
    void onCreateScreen();

    // The PSP layout; the PS2 members are 0xC further on, and its bools are 4 bytes.
    /* 0x000 */ char Unknown000[0x9C]; // cOVState
    /* 0x09C */ int mPauseMenuOptions[8];
    /* 0x0BC */ int mPauseMenuNumOptions;
    /* 0x0C0 */ char Unknown0C0[0x50];
    /* 0x110 */ int mPauseMenuType; // tOVStateEnum
};

#endif /* COVTEMPLATE_PAUSEMENU_H */
