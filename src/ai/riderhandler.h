#ifndef AI_RIDERHANDLER_H
#define AI_RIDERHANDLER_H

#include "common.h"

enum eMotionState {
    MS_Ground = 0,
    MS_Air = 1,
    MS_Wipeout = 2,
    MS_Static = 3,
    MS_Railslide = 4,
    MS_Handplant = 5,
    MS_Num = 6,
};

// Drives a rider's physics state machine. The PS2 offsets differ from the PSP build (MotionState is at 0x7F4
// there). Only the members used by decompiled code are declared.
class cRiderHandler {
public:
    eMotionState _getMotionState() const { return MotionState; }
    void _setMotionState(eMotionState state);
    void loseMotionState(eMotionState state);
    void gainMotionState(eMotionState state);

    /* 0x000 */ char Unknown000[0xDE0];
    /* 0xDE0 */ eMotionState MotionState;
};

#endif /* AI_RIDERHANDLER_H */
