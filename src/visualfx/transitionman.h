#ifndef VISUALFX_TRANSITIONMAN_H
#define VISUALFX_TRANSITIONMAN_H

#include "common.h"

// Screen transition effects. The PSP build's cTransitionObj has only static members.
class cTransitionObj {
public:
    static void InitializeBuffers();

    static bool mbBufferUsed[4];
};

// A view's screen transition manager. Only what decompiled code uses is declared.
class cTransitionMan {
public:
    void EndTransition();
    float GetTransitionTimeLeft();
    bool IsTransitionPending();
    bool IsTransitionActive() { return mbPlayingTransition; }

    /* 0x00 */ char Unknown00[0x44]; // cObjNode, cScriptObjTransition, mNumPause
    /* 0x44 */ bool mbPlayingTransition; // PSP 0x40
    /* 0x48 */ float mfCurrentTime;
    /* 0x4C */ char Unknown4C[0x8]; // mTransitionIn, mTransitionOut
    /* 0x54 */ float mfInTime;
    /* 0x58 */ float mfHoldTime;
    /* 0x5C */ float mfOutTime;
    /* 0x60 */ bool mUsingScreenGrab;
    /* 0x64 */ bool mRequestingScreenGrab;
};

#endif /* VISUALFX_TRANSITIONMAN_H */
