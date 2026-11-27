#ifndef FE_FEREAL_H
#define FE_FEREAL_H

#include "common.h"

// Flags of the front end's movies to play (small data; see docs/unnamed_symbols.md).
extern unsigned int D_004A19CC;

// The front end's real-time scenes. Only what decompiled code uses is declared.
class cRealFE {
public:
    static void playAttractMovie() { D_004A19CC |= 4; }
    // Loads the front end's character animations into the animation database and the game's map.
    static void loadCharAnimations();
    static void setStartState(int state) { mStartState = state; }

    static int mStartState;
};

#endif /* FE_FEREAL_H */
