#ifndef AI_CONTROL_NATURALAIRCONTROL_H
#define AI_CONTROL_NATURALAIRCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

struct tNaturalAirCmd;

// The natural air control's saved state (PSP names, 4-byte bool). Size 0x14.
class cNaturalAirControlState {
public:
    /* 0x00 */ float LimitAng;
    /* 0x04 */ float LimitMag;
    /* 0x08 */ bool IsPunchHeld;
    /* 0x0C */ bool IsGrabHeld;
    /* 0x10 */ int InitGrabHeld;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state (0x14). Size 0x20 on the PS2 (without cRider).
class cNaturalAirControl : public cNaturalAirControlState, virtual public cRider {
public:
    void update(const tNaturalAirCmd& cmd);
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
};

#endif /* AI_CONTROL_NATURALAIRCONTROL_H */
