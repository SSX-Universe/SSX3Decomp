#ifndef MAIN_GAMESTATE_H
#define MAIN_GAMESTATE_H

#pragma interface

#include "common.h"

class cUIThing;
class cGame;
class cReplayFramePtr;

// The game-flow states (PSP names and values; cOVStateManager::gotoOverlay confirms PreEvent 2 and PostEvent 7).
enum eGFState {
    kGFSM_Null = 0,
    kGFSM_EventStart = 1,
    kGFSM_PreEvent = 2,
    kGFSM_Gate = 3,
    kGFSM_Riding = 4,
    kGFSM_Finishline = 5,
    kGFSM_End = 6,
    kGFSM_PostEvent = 7,
    kGFSM_EndWait = 8,
    kGFSM_TransportWait = 9,
    kGFSM_TrackStart = 10,
    kGFSM_SectionLoad = 11,
    kGFSM_Podium = 12,
    kGFSM_NextHeat = 13,
    kGFSM_UserSelect = 14,
    kGFSM_SessionTeleport = 15,
    kGFSM_ReplayStart = 16,
    kGFSM_NumStates = 17,
};

// Base class of the game states. Virtual slots (from scripts/vtable_slots.py): 1 destructor, 2 preloadInit,
// 3 preloadUpdate, 4 preloadCancel, 5 gainFocus, 6 update, 7 loseFocus, 8 isPreloadComplete, 9 onWidgetEvent.
// The vtable pointer sits at 0xC, after the data members.
class cGameState {
public:
    cGameState()
    {
        mNextState = kGFSM_Null;
        mpGame = 0;
        mStartupFlag = 0;
    }
    virtual ~cGameState() {} // inline: derived destructors store the base vtable (0x0047D6E8)
    void gotoNextState();
    // Preloads for nextState (name from the PSP method list; the signature is inferred).
    void preloadNextState(int nextState);
    void overlayDone() { mOverlayDone = true; }
    virtual void preloadInit();
    virtual void preloadUpdate();
    virtual void preloadCancel();
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    virtual bool isPreloadComplete();
    virtual void onWidgetEvent(cUIThing*, unsigned int);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    static cGame* mpGame;

    /* 0x00 */ int mNextState; // eGFState in the PSP build
    /* 0x04 */ int mStartupFlag;
    /* 0x08 */ bool mOverlayDone;
};

// The states cGame embeds, in its member order (PSP layouts; bool is a word here, so the PS2 classes
// with bools are larger, as cGame's constructor confirms). mNextState values are eGFState in the PSP build. Constructors cGame inlines are defined
// here; the out-of-line ones sit before each state's gainFocus.

// The state at the start of an event.
class cGFEventStartState : public cGameState {
public:
    // How the event was entered: the startupFlag gainFocus gets (PSP names).
    enum eStartUpFlag {
        keStartUpFlag_QuickEvent = 0,
        keStartUpFlag_WCEventEntry = 1,
        keStartUpFlag_Restart = 2,
        keStartUpFlag_NextHeat = 3,
    };

    // PSP names.
    enum eEventStartSubState {
        keEventStartSubState_WaitNISTransition = 0,
        keEventStartSubState_SetupEvent = 1,
        keEventStartSubState_WaitLoading = 2,
        keEventStartSubState_WaitNIS = 3,
        keEventStartSubState_Complete = 4,
    };

    cGFEventStartState();
    virtual ~cGFEventStartState() {}
    void ReadyEvent(); // PSP name
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x10 */ bool mPurgeCPURiders;
    /* 0x14 */ bool mHasTransitionNIS;
    /* 0x18 */ bool mPauseOnLoad;
    /* 0x1C */ eEventStartSubState mSubState;
};

// The state before an event (no members of its own).
class cGFPreEventState : public cGameState {
public:
    cGFPreEventState() { mNextState = kGFSM_Gate; }
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    void ResetGameState(); // PSP name
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state at the start gate (no members of its own).
class cGFGateState : public cGameState {
public:
    cGFGateState() { mNextState = kGFSM_Riding; }
    virtual ~cGFGateState() {}
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    virtual void update();
    // Runs the current location's world script function, if it has one.
    // The mangled name takes an argument the PS2 body doesn't use.
    virtual void gainFocus(int unused);
    void runScript(unsigned int funcId);
};

// The state while riding.
class cGFRidingState : public cGameState {
public:
    cGFRidingState() { mNextState = kGFSM_Finishline; }
    virtual ~cGFRidingState() {}
    virtual void gainFocus(int startupFlag);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state at the finish line.
class cGFFinishlineState : public cGameState {
public:
    cGFFinishlineState();
    virtual ~cGFFinishlineState() {}
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x10 */ int mSubState;
    /* 0x14 */ int mShowEventResultsDelay;
};

// The state at the end of an event.
class cGFEndState : public cGameState {
public:
    cGFEndState() { mNextState = kGFSM_EndWait; }
    virtual ~cGFEndState() {}
    virtual void gainFocus(int startupFlag);
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state after an event (no members of its own).
class cGFPostEventState : public cGameState {
public:
    cGFPostEventState() { mNextState = kGFSM_EndWait; }
    virtual void gainFocus(int startupFlag);
    void update();
    void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state waiting after the end of an event.
class cGFEndWaitState : public cGameState {
public:
    cGFEndWaitState() { mNextState = kGFSM_SectionLoad; }
    virtual ~cGFEndWaitState() {}
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state waiting for a transport.
class cGFTransportWaitState : public cGameState {
public:
    cGFTransportWaitState() { mNextState = kGFSM_TrackStart; }
    virtual ~cGFTransportWaitState() {}
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state at the start of a track.
class cGFTrackStartState : public cGameState {
public:
    cGFTrackStartState();
    virtual ~cGFTrackStartState() {}
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    virtual void gainFocus(int startupFlag);
    virtual void loseFocus();
    virtual bool isPreloadComplete();

    virtual void update();
    virtual void preloadCancel();
    virtual void preloadInit();
    virtual void preloadUpdate();

    /* 0x10 */ int mPreLoadState; // 5 when preloading is done
    /* 0x14 */ bool mPlayFirstTimeBCVideo;
    /* 0x18 */ int mPreLoadTicks;
    /* 0x1C */ bool mCheckTransportEnd; // set until the transport sequence ends and the sky can swap
};

// The state loading a section.
class cGFSectionLoadState : public cGameState {
public:
    cGFSectionLoadState();
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x10 */ int mSubState;
};

// The state on the podium (no members of its own).
class cGFPodiumState : public cGameState {
public:
    cGFPodiumState() { mNextState = kGFSM_PostEvent; }
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state between heats.
class cGFNextHeatState : public cGameState {
public:
    cGFNextHeatState()
    {
        mNextState = kGFSM_EventStart;
        mStartupFlag = cGFEventStartState::keStartUpFlag_NextHeat;
        WaitTicks = 0;
        PlayTransport = false;
    }
    virtual void gainFocus(int startupFlag);
    virtual void update();
    virtual void loseFocus();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    // The steps of update (PSP names). The PS2 adds a fourth step, 3, that moves on to the next state.
    enum eNextHeatStatus {
        NH_PURGING = 0,
        NH_LOADINGAI = 1,
        NH_READY = 2,
    };

    /* 0x10 */ int CurrentNextHeatState; // eNextHeatStatus in the PSP build
    /* 0x14 */ int WaitTicks;
    /* 0x18 */ bool PlayTransport;
};

// The state choosing the next location.
class cGFUserSelectState : public cGameState {
public:
    // PSP names.
    enum eUserSelectStatus {
        US_WAITSTARTNIS = 0,
        US_WAITOVERLAY = 1,
        US_WAITLEAVE = 2,
        US_WAITEND = 3,
    };
    enum eUserSelectMode {
        keUserSelectMode_Lodge = 0,
        keUserSelectMode_TransportPauseMenu = 1,
        keUserSelectMode_Transport = 2,
        keUserSelectMode_TransportNoTransitionIn = 3,
        keUserSelectMode_Num = 4,
    };

    cGFUserSelectState();
    virtual void gainFocus(int startupFlag);
    virtual void update();
    void setNextLocation(int location) { mNextLocation = location; } // PSP name
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x10 */ eUserSelectStatus mCurrState;
    /* 0x14 */ eUserSelectMode mMode;
    /* 0x18 */ int mNextLocation;
    /* 0x1C */ bool mWaitingForOverlay;
    /* 0x20 */ bool mShowLoadMessage;
};

// The state teleporting to another session (no members of its own).
class cGFSessionTeleportState : public cGameState {
public:
    cGFSessionTeleportState() { mNextState = kGFSM_TrackStart; }
    virtual void gainFocus(int startupFlag);
    void update();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

// The state starting a replay (no members of its own).
class cGFReplayStartState : public cGameState {
public:
    cGFReplayStartState() { mNextState = kGFSM_Riding; }
    void gainFocus(int startupFlag);
    void loseFocus();
    void update();
    // PSP names; empty.
    void writeToReplayFrame(cReplayFramePtr* data) {}
    void readFromReplayFrame(cReplayFramePtr* data) {}
};


// Out-of-line copies in inline/gamestate_243C80 (#pragma implementation).

inline void cGameState::preloadInit() {}

inline void cGameState::preloadUpdate() {}

inline void cGameState::preloadCancel() {}

inline void cGameState::gainFocus(int) {}

inline void cGameState::update() {}

inline void cGameState::loseFocus() {}

inline bool cGameState::isPreloadComplete()
{
    return true;
}

inline void cGameState::onWidgetEvent(cUIThing *, unsigned int) {}

#endif /* MAIN_GAMESTATE_H */
