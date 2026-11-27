#ifndef AI_CONTROL_GATECONTROL_H
#define AI_CONTROL_GATECONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Mostly not mapped; sized so that cGateControl is 0x20 bytes on the PS2.
class cGateControlState {
public:
    void loseFocus(eControlState next) {} // empty on the PS2: no out-of-line copy
    // PSP names.
    enum eGateState {
        GS_GateRock = 0,
        GS_GateLaunch = 1,
        GS_Sit = 2,
        GS_GetupFromSit = 3,
    };

    /* 0x00 */ eGateState GateState;
    /* 0x04 */ char Unknown04[0x18];
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x20 on the PS2 (without cRider).
class cGateControl : public cGateControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void setGateRock() { GateState = GS_GateRock; }
};

#endif /* AI_CONTROL_GATECONTROL_H */
