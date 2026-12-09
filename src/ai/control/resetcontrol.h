#ifndef AI_CONTROL_RESETCONTROL_H
#define AI_CONTROL_RESETCONTROL_H
#pragma interface

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

class cReplayFramePtr;

struct tResetCmd;

// The reset control's saved state (PSP layout, 4-byte bool). Size 0x8.
class cResetControlState {
public:
    void loseFocus(eControlState next) {} // empty on the PS2: no out-of-line copy
    /* 0x00 */ bool IsAutoReset;
    /* 0x04 */ float FadePercent;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state (0x8). Size 0x10 on the PS2 (without cRider).
class cResetControl : public cResetControlState, virtual public cRider {
public:
    void update(const tResetCmd& cmd);
    void gainFocus(eControlState prev);
    void setIsAutoReset(bool isAutoReset) { IsAutoReset = isAutoReset; }
    bool shouldTransition();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

#endif /* AI_CONTROL_RESETCONTROL_H */
