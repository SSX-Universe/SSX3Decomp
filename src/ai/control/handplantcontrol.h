#ifndef AI_CONTROL_HANDPLANTCONTROL_H
#define AI_CONTROL_HANDPLANTCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cHandplantControl is 0x20 bytes on the PS2.
class cHandplantControlState {
public:
    /* 0x00 */ float EnterSec;
    /* 0x04 */ float CurBalance;
    /* 0x08 */ bool IsMissedHandplant;
    /* 0x0C */ bool IsRailSpline;
    /* 0x10 */ int HandplantType; // eHandplantType
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x20 on the PS2 (without cRider).
class cHandplantControl : public cHandplantControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
};

#endif /* AI_CONTROL_HANDPLANTCONTROL_H */
