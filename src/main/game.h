#ifndef MAIN_GAME_H
#define MAIN_GAME_H

#include "common.h"

class cAI;
class cBXNash;
class cCamera;

// Owns the cameras of the player views. Layout from the PSP debug info, checked against PS2 code: the PS2
// build reads the current view index at 0x14, straight after PlayerCamera (the PSP build has m_GFState and
// m_uiNumView in between). Only the members used by decompiled code are declared.
class cGameViewMan {
public:
    cCamera* getCurrentView() const { return PlayerCamera[m_uiCurrentView]; }

    /* 0x00 */ unsigned int m_uiNumPlayers;
    /* 0x04 */ cCamera* PlayerCamera[4];
    /* 0x14 */ unsigned int m_uiCurrentView;
};

// The running game. Only the members used by decompiled code are declared.
class cTransitionMan;

class cGame {
public:
    cCamera* getCurrentRenderView();
    bool isPreloadedStateReady();
    void setState(int state, int startupFlag, bool update);
    void updateState();
    cAI* getAI() { return AI; }
    cBXNash* getNash() { return BXNash; }
    void setPreloadState(int iNextState);
    cTransitionMan* getTransitionMan(int viewIndex);

    // The PSP build has AI at 0x14 and BXNash at 0x28 (8 bytes further on), the same managers up to
    // SectionMan (0x7C) and InputSync (0x80), then a cPauseState at 0x84 and ViewMan at 0x88; on PS2 ViewMan
    // is at 0x84.
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ cAI* AI;
    /* 0x10 */ char Unknown10[0x10];
    /* 0x20 */ cBXNash* BXNash;
    /* 0x24 */ char Unknown24[0x38];
    /* 0x5C */ cTransitionMan* TransitionMan[2]; // one per player
    /* 0x64 */ char Unknown64[0x20];
    /* 0x84 */ cGameViewMan* ViewMan;
    /* 0x88 */ char Unknown88[0x180];
    /* 0x208 */ int mPendingPreloadStateID;
    /* 0x20C */ int mPreloadStateID;
    /* 0x210 */ int mPendingStateID;
    /* 0x214 */ int mCurrentStateID;
    /* 0x218 */ int mPrevStateID;
    /* 0x21C */ int mPendingStateStartupFlag;
};

#endif /* MAIN_GAME_H */
