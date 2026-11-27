#ifndef AI_CONTROL_BOARDPRESSCONTROL_H
#define AI_CONTROL_BOARDPRESSCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

// Not mapped yet; sized so that cBoardPressControl is 0x20 bytes on the PS2.
class cBoardPressControlState {
public:
    /* 0x00 */ int State; // eBoardPressState
    /* 0x04 */ float BalanceSec;
    /* 0x08 */ float OffBalanceSec;
    /* 0x0C */ float PressTimer;
    /* 0x10 */ bool IsOllieHeld;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x20 on the PS2 (without cRider).
class cBoardPressControl : public cBoardPressControlState, virtual public cRider {
public:
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
    void func_001304D0();
    void forceExit();
    void autoCompletePivot();
    void blendOutOfPivot(); // sets State to 1; see docs/unnamed_symbols.md
};

#endif /* AI_CONTROL_BOARDPRESSCONTROL_H */
