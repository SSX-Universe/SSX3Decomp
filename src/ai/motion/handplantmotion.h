#ifndef AI_MOTION_HANDPLANTMOTION_H
#define AI_MOTION_HANDPLANTMOTION_H

#include "common.h"
#include "vector.h"
#include "ai/rider.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

class cReplayFramePtr;
struct tIntersectInfo;

// The handplant's saved state (names from the PSP build). Size 0xA0; only the members used by decompiled
// code are declared.
struct cHandplantMotionState {
    /* 0x00 */ t4Vector InitPos;
    /* 0x10 */ t4Vector ExitVel;
    /* 0x20 */ t4Vector SplineDir;
    /* 0x30 */ t4Vector SplinePos;
    /* 0x40 */ char Unknown40[0x44];
    /* 0x84 */ float EnterSec;
    /* 0x88 */ char Unknown88[0xC];
    /* 0x94 */ bool Toeside; // passed to cHandplantControl::init
    /* 0x98 */ char Unknown98[0x8];
};

// The rider motion used during a handplant.
class cHandplantMotion : public cHandplantMotionState, virtual public cRider {
public:
    void gainFocus(eMotionState prev);
    void loseFocus(eMotionState next);
    void step();
    void resolve();
    void calcExitVel();
    void init(float enterSec, const tIntersectInfo& info);
    bool isToeside() const { return Toeside; } // PSP inline
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

#endif /* AI_MOTION_HANDPLANTMOTION_H */
