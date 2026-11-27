#ifndef AI_MOTION_GROUNDMOTION_H
#define AI_MOTION_GROUNDMOTION_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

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
    void gainFocus(eMotionState prev);
    void loseFocus(eMotionState next);
    void step();
};

#endif /* AI_MOTION_GROUNDMOTION_H */
