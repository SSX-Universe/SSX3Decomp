#ifndef FE_OVSTATES_H
#define FE_OVSTATES_H

#include "common.h"
#include "ui/uistate.h"

class cUIThing;

// The PDA overlay's template. Only what decompiled code uses is declared.
class cPDATemplate : public cUIState {
public:
    cPDATemplate(cUIEngine* engine) : cUIState(engine) {}
    virtual void onCreateScreen();
};

// What the overlay manager does next (PSP values).
enum tOVManagerStatus {
    kOVSTATUS_IDLE = 0,
    kOVSTATUS_GOTONEXT = 1,
    kOVSTATUS_EXIT = 2,
    kOVSTATUS_PURGENORMAL = 3,
    kOVSTATUS_GOTOMAP = 4,
};

// Manages the overlay states. Its unit isn't split yet; only what decompiled code uses is declared.
class cOVStateManager {
public:
    static void addPDATemplate();
    static void removePDATemplate();
    static void setStatus(tOVManagerStatus status) { mStatus = status; }

    static cPDATemplate* mpPDATemplate;
    static tOVManagerStatus mStatus; // gp-0x9F4
};

// An overlay (in-game menu) state. Members from the PSP build (bools are 4 bytes on the PS2). Only what
// decompiled code uses is declared.
class cOVState : public cUIState {
public:
    void onWidgetEvent(cUIThing* widget, unsigned int event);
    void onCreateScreen();
    void onDestroyScreen();
    void triggerTextFade(char* pTextName, char* pAnimName);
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
