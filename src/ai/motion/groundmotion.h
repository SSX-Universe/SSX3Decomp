#ifndef AI_MOTION_GROUNDMOTION_H
#define AI_MOTION_GROUNDMOTION_H
#pragma interface

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

class cReplayFramePtr;

// The ground motion's saved state (PSP names, 4-byte bool). Size 0x18.
class cGroundMotionState {
public:
    /* 0x00 */ float ChatterTime;
    /* 0x04 */ float PowderDepth1G;
    /* 0x08 */ float PowderDepth3G;
    /* 0x0C */ bool ForceNaturalAir;
    /* 0x10 */ int AITickOnGainFocus;
    /* 0x14 */ int AITickOnLoseFocus;
};

// The rider motion used on the ground. Derives from cRider virtually; its pointer to the shared cRider is at 0x18.
class cGroundMotion : public cGroundMotionState, virtual public cRider {
public:
    cGroundMotion();
    void gainFocus(eMotionState prev);
    void loseFocus(eMotionState next);
    void step();
    void resolve();
    bool setupGroundVectors(tIntersectInfo& ti, float& latOffset);
    float getBoostForce(const tSurfData* snow);
    float getSlipForce(const tSurfData* snow, float v, float gforce);
    void checkWallCollisions();
    float getDigForce(const tSurfData* snow, float dv, float sv, float lean);
    // The push of the snow at a depth (positive is above the surface). The last argument is unused.
    float getSnowForce(const tSurfData* snow, float d, float v, float dt);
    void writeToReplayFrame(cReplayFramePtr* data);
    void readFromReplayFrame(cReplayFramePtr* data);
    int getAITickOnGainFocus() { return AITickOnGainFocus; } // PSP name
    void notifyNaturalAir() { AITickOnLoseFocus = -1; } // PSP name
};

#endif /* AI_MOTION_GROUNDMOTION_H */
