#ifndef AI_CONTROL_RESETCONTROL_H
#define AI_CONTROL_RESETCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cResetControl is 0x10 bytes on the PS2.
class cResetControlState {
public:
    void loseFocus(eControlState next) {} // empty on the PS2: no out-of-line copy
    /* 0x00 */ char Unknown00[0xC];
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x10 on the PS2 (without cRider).
class cResetControl : public cResetControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
};

#endif /* AI_CONTROL_RESETCONTROL_H */
