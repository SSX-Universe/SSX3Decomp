#ifndef AI_CONTROL_NATURALAIRCONTROL_H
#define AI_CONTROL_NATURALAIRCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cNaturalAirControl is 0x20 bytes on the PS2.
class cNaturalAirControlState {
public:
    /* 0x00 */ char Unknown00[0x1C];
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x20 on the PS2 (without cRider).
class cNaturalAirControl : public cNaturalAirControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
};

#endif /* AI_CONTROL_NATURALAIRCONTROL_H */
