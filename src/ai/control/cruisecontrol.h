#ifndef AI_CONTROL_CRUISECONTROL_H
#define AI_CONTROL_CRUISECONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cCruiseControl is 0x10 bytes on the PS2.
class cCruiseControlState {
public:
    /* 0x00 */ char Unknown00[0xC];
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x10 on the PS2 (without cRider).
class cCruiseControl : public cCruiseControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
};

#endif /* AI_CONTROL_CRUISECONTROL_H */
