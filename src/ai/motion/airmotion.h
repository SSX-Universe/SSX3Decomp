#ifndef AI_MOTION_AIRMOTION_H
#define AI_MOTION_AIRMOTION_H

#include "common.h"
#include "ai/riderhandler.h"

class cRider;

// The rider motion used while airborne. Only the members used by decompiled code are declared.
class cAirMotion {
public:
    void gainFocus(eMotionState prev);

    /* 0x00 */ bool IsLandVelAlign; // set when the motion being left is MS_Handplant
    /* 0x04 */ cRider* Rider;
};

#endif /* AI_MOTION_AIRMOTION_H */
