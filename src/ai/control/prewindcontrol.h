#ifndef AI_CONTROL_PREWINDCONTROL_H
#define AI_CONTROL_PREWINDCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x10 on the PS2 (without cRider).
class cPrewindControl : virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
    float func_0012F118(bool& noInput); // see docs/unnamed_symbols.md
};

#endif /* AI_CONTROL_PREWINDCONTROL_H */
