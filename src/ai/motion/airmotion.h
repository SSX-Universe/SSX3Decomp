#ifndef AI_MOTION_AIRMOTION_H
#define AI_MOTION_AIRMOTION_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// The rider motion used while airborne. Only the members used by decompiled code are declared.
class cAirMotionState {
public:
    /* 0x00 */ bool IsLandVelAlign; // set when the motion being left is MS_Handplant
};

// Derives from cRider virtually; its pointer to the shared cRider is at 0x04.
class cAirMotion : public cAirMotionState, virtual public cRider {
public:
    bool checkTerrainCollisions(t4Vector& pos); // PSP name
    void intersectBoard(tIntersectInfo& info); // PSP name
    void gainFocus(eMotionState prev);
    void loseFocus(eMotionState next);
    void step();
    void resolve();
};

#endif /* AI_MOTION_AIRMOTION_H */
