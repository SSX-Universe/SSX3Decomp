#ifndef AI_CONTROL_RAILSLIDECONTROL_H
#define AI_CONTROL_RAILSLIDECONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cRailslideControl is 0x10 bytes on the PS2.
class cRailslideControlState {
public:
    /* 0x00 */ float RSpinAngle;
    /* 0x04 */ int PrevGrindHeld;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x10 on the PS2 (without cRider).
class cRailslideControl : public cRailslideControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
    bool checkForUberGrind(int grind);
    void playGainFocusAnim(bool isFirst);
};

#endif /* AI_CONTROL_RAILSLIDECONTROL_H */
