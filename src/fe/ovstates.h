#ifndef FE_OVSTATES_H
#define FE_OVSTATES_H

#include "common.h"
#include "ui/uistate.h"

class cUIThing;

// The PDA overlay's template. Only what decompiled code uses is declared.
class cPDATemplate : public cListNode {
};

// Manages the overlay states. Its unit isn't split yet; only what decompiled code uses is declared.
class cOVStateManager {
public:
    static void removePDATemplate();

    static cPDATemplate* mpPDATemplate;
};

// An overlay (in-game menu) state. Members from the PSP build (bools are 4 bytes on the PS2). Only what
// decompiled code uses is declared.
class cOVState : public cUIState {
public:
    void onWidgetEvent(cUIThing* widget, unsigned int event);
    void onCreateScreen();
    void onDestroyScreen();
    virtual void onRender2D();
    virtual void onUpdate();

    /* 0x48 */ bool mDoneTransition;
    /* 0x4C */ bool mAllowPauseMenu;
    /* 0x50 */ bool mRestoreCutSceneMode;
    /* 0x54 */ bool mRemovePDA;
};

// The replay overlay. Only what decompiled code uses is declared.
class cOVState_REPLAY : public cOVState {
public:
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    /* 0x58 */ char Unknown58[0x44];
    /* 0x9C */ bool mShowPopupMenu; // PSP 0x90
};

#endif /* FE_OVSTATES_H */
