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

enum eControlState {
    CS_Cruise = 0,
    CS_BoardPress = 1,
    CS_Prewind = 2,
    CS_Bump = 3,
    CS_NaturalAir = 4,
    CS_Spin = 5,
    CS_Gate = 6,
    CS_Railslide = 7,
    CS_Wipeout = 8,
    CS_Reset = 9,
    CS_FinishLine = 10,
    CS_Handplant = 11,
    CS_UberGrind = 12,
    CS_Void = 13,
    CS_Num = 14,
};

// One name per eControlState (PSP name).
extern const char* ControlStateNames[];

class cRider;
class cReplayFramePtr;

// Drives a rider's physics state machine. The PS2 offsets differ from the PSP build (MotionState is at 0x7F4
// there). Only the members used by decompiled code are declared.
class cRiderHandler {
public:
    eMotionState _getMotionState() const { return MotionState; }
    eControlState _getControlState() const { return ControlState; }
    const char* _getControlStateName() const;
    void _setMotionState(eMotionState state);
    void _setControlState(eControlState state);
    void loseMotionState(eMotionState state);
    void gainMotionState(eMotionState state);
    void loseControlState(eControlState state);
    void gainControlState(eControlState state);
    void stepMotion();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x000 */ char Unknown000[0x18];
    /* 0x018 */ cRider* Rider;
    /* 0x01C */ char Unknown01C[0xDC4];
    /* 0xDE0 */ eMotionState MotionState;
    /* 0xDE4 */ eControlState ControlState;
    /* 0xDE8 */ char UnknownDE8[0x8];
};

#endif /* AI_RIDERHANDLER_H */
