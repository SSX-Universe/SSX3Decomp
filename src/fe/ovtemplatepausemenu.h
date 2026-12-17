#ifndef FE_OVTEMPLATEPAUSEMENU_H
#define FE_OVTEMPLATEPAUSEMENU_H
#pragma interface

#include "common.h"
#include "fe/ovstates.h"

class cUIState;
class cUIInput;

class cUIThread;
class cUIScreen;

class cOVTemplate_PauseMenu : public cOVState {
public:
    static unsigned char mSelectedMenuIndex; // the item the pause menu was last on
    cOVTemplate_PauseMenu() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVTemplate_PauseMenu(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) { mpThread = 0; }
    virtual ~cOVTemplate_PauseMenu() {} // inline: derived destructors expand it (a July 17 linkonce)
    void onGainFocus(cUIState* pPrevState);
    void onLoseFocus(cUIState *);
    bool onInputBegin(cUIInput* pInput);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    void onCreateScreen();
    bool onGainTransition(bool bFirstTime);
    void onDestroyScreen();
    void setPDAIconColor(int type, bool focus);
    void onUpdate();
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);

    // The PSP layout; the PS2 members are 0xC further on, and its bools are 4 bytes.
    /* 0x09C */ int mPauseMenuOptions[8];
    /* 0x0BC */ int mPauseMenuNumOptions;
    /* 0x0C0 */ cUIScreen* UnknownC0; // mpScreen in the PSP build, which would hide cUIState::mpScreen
    /* 0x0C4 */ cUIThread* mpThread;
    /* 0x0C8 */ float mNewMailAlpha;
    /* 0x0CC */ float mNewMailAlphaDiff;
    /* 0x0D0 */ bool mScreenExiting;
    /* 0x0D4 */ bool mMoveIcons; // the menu icons still have to be shown and stacked
    /* 0x0D8 */ bool mPauseOptionUnlocked[14]; // PSP name (13 there); per option; a set one is drawn in the second pair of colours
    /* 0x110 */ int mPauseMenuType; // tOVStateEnum
};

#endif /* FE_OVTEMPLATEPAUSEMENU_H */
