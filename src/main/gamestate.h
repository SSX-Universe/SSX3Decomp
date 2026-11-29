#ifndef MAIN_GAMESTATE_H
#define MAIN_GAMESTATE_H

#include "common.h"

class cUIThing;

// Base class of the game states. Virtual slots (from scripts/vtable_slots.py): 1 destructor, 2 preloadInit,
// 3 preloadUpdate, 4 preloadCancel, 5 gainFocus, 6 update, 7 loseFocus, 8 isPreloadComplete, 9 onWidgetEvent.
// The vtable pointer sits at 0xC, after the data members.
class cGameState {
public:
    virtual ~cGameState() {} // inline: derived destructors store the base vtable (0x0047D6E8)
    void gotoNextState();
    void overlayDone() { mOverlayDone = true; }
    virtual void preloadInit();
    virtual void preloadUpdate();
    virtual void preloadCancel();
    virtual void gainFocus();
    virtual void update();
    virtual void loseFocus();
    virtual bool isPreloadComplete();
    virtual void onWidgetEvent(cUIThing*, unsigned int);

    /* 0x00 */ int mNextState; // eGFState in the PSP build
    /* 0x04 */ int mStartupFlag;
    /* 0x08 */ bool mOverlayDone;
};

// The state at the start gate (no members of its own).
class cGFGateState : public cGameState {
public:
    virtual ~cGFGateState();
    virtual void update();
    // Runs the current location's world script function, if it has one.
    // The mangled name takes an argument the PS2 body doesn't use.
    void gainFocus(int unused);
    void runScript(unsigned int funcId);
};

// The state at the start of a track.
class cGFTrackStartState : public cGameState {
public:
    virtual ~cGFTrackStartState();
    virtual void loseFocus();
    virtual bool isPreloadComplete();

    virtual void update();
    virtual void preloadCancel();

    /* 0x10 */ int mPreLoadState; // 5 when preloading is done
    /* 0x14 */ bool mPlayFirstTimeBCVideo;
    /* 0x18 */ int mPreLoadTicks;
    /* 0x1C */ bool mCheckTransportEnd; // set until the transport sequence ends and the sky can swap
};

#endif /* MAIN_GAMESTATE_H */
