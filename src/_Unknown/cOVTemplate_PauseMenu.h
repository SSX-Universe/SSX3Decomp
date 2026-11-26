#ifndef COVTEMPLATE_PAUSEMENU_H
#define COVTEMPLATE_PAUSEMENU_H

#include "common.h"
#include "fe/ovstates.h"

class cUIState;
class cUIInput;

class cUIThread;

class cOVTemplate_PauseMenu : public cOVState {
public:
    void onLoseFocus(cUIState *);
    bool onInputBegin(cUIInput* pInput);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    void onCreateScreen();
    void onDestroyScreen();

    // The PSP layout; the PS2 members are 0xC further on, and its bools are 4 bytes.
    /* 0x058 */ char Unknown058[0x44];
    /* 0x09C */ int mPauseMenuOptions[8];
    /* 0x0BC */ int mPauseMenuNumOptions;
    /* 0x0C0 */ char Unknown0C0[0x4];
    /* 0x0C4 */ cUIThread* mpThread;
    /* 0x0C8 */ char Unknown0C8[0x48];
    /* 0x110 */ int mPauseMenuType; // tOVStateEnum
};

#endif /* COVTEMPLATE_PAUSEMENU_H */
