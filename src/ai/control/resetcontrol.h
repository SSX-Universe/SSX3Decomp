#ifndef AI_CONTROL_RESETCONTROL_H
#define AI_CONTROL_RESETCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Mostly not mapped; sized so that cResetControl is 0x10 bytes on the PS2. PSP member names.
class cResetControlState {
public:
    void loseFocus(eControlState next) {} // empty on the PS2: no out-of-line copy
    /* 0x00 */ bool IsAutoReset;
    /* 0x04 */ float FadePercent;
    /* 0x08 */ char Unknown08[0x4];
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x10 on the PS2 (without cRider).
class cResetControl : public cResetControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void setIsAutoReset(bool isAutoReset) { IsAutoReset = isAutoReset; }
};

#endif /* AI_CONTROL_RESETCONTROL_H */
