#ifndef AI_CONTROL_SPINCONTROL_H
#define AI_CONTROL_SPINCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cSpinControl is 0x60 bytes on the PS2.
class cSpinControlState {
public:
    /* 0x00 */ char Unknown00[0x5C];
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x60 on the PS2 (without cRider).
class cSpinControl : public cSpinControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
    float func_00135F70(bool& noInput); // see docs/unnamed_symbols.md
    float func_001360C8(bool& noInput);
    float func_00136100();
    float func_00136168();
};

#endif /* AI_CONTROL_SPINCONTROL_H */
