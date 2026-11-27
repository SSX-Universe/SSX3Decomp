#ifndef FE_FEREAL_H
#define FE_FEREAL_H

#include "common.h"

// The front end's real-time scenes. Only what decompiled code uses is declared.
class cRealFE {
public:
    static void setStartState(int state) { mStartState = state; }

    static int mStartState;
};

#endif /* FE_FEREAL_H */
