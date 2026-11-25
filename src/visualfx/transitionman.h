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
};

#endif /* VISUALFX_TRANSITIONMAN_H */
