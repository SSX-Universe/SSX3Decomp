#ifndef AI_MOTION_AIRMOTION_H
#define AI_MOTION_AIRMOTION_H
#pragma interface

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

class cReplayFramePtr;

// The rider motion used while airborne. Only the members used by decompiled code are declared.
class cAirMotionState {
public:
    /* 0x00 */ bool IsLandVelAlign; // set when the motion being left is MS_Handplant
};

// Derives from cRider virtually; its pointer to the shared cRider is at 0x04.
class cAirMotion : public cAirMotionState, virtual public cRider {
public:
    bool checkTerrainCollisions(t4Vector& terrainNorm); // PSP name
    // Tests a line through the board along the rider's up axis and tells a hit object; returns the hit depth.
    float intersectBoard(tIntersectInfo& ti); // PSP name
    // Starts the landing animation that fits the spin speed (PSP names).
    void chooseFakieLandAnim(float normSpeed);
    void chooseLandAnim(float normSpeed);
    void writeToReplayFrame(cReplayFramePtr* data);
    void readFromReplayFrame(cReplayFramePtr* data);
    void gainFocus(eMotionState prev);
    void loseFocus(eMotionState next);
    void step();
    void resolve();
};

#endif /* AI_MOTION_AIRMOTION_H */
