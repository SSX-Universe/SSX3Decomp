#ifndef AI_MOTION_STATICMOTION_H
#define AI_MOTION_STATICMOTION_H
#pragma interface

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// The rider motion used while the rider is held still. No state of its own; size 0x10 on the PS2 (without cRider).
class cStaticMotion : virtual public cRider {
public:
    void gainFocus(eMotionState prev) {} // empty on the PS2: no out-of-line copy
    void loseFocus(eMotionState next) {} // empty on the PS2: no out-of-line copy
    void step();
    void resolve();
};

#endif /* AI_MOTION_STATICMOTION_H */
