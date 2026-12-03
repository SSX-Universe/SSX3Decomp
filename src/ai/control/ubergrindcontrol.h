#ifndef AI_CONTROL_UBERGRINDCONTROL_H
#define AI_CONTROL_UBERGRINDCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

class cReplayFramePtr;

struct tUberGrindCmd;

// The uber grind control's saved state (PSP names). Size 0x8.
class cUberGrindControlState {
public:
    void loseFocus(eControlState next) {} // empty on the PS2: no out-of-line copy
    void setCurrentGrind(int grind) { CurrentGrind = grind; }
    int getCurrentGrind() const { return CurrentGrind; }

    /* 0x00 */ int GrindState; // eGrindState in the PSP build
    /* 0x04 */ int CurrentGrind;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state (0x8). Size 0x10 on the PS2 (without cRider).
class cUberGrindControl : public cUberGrindControlState, virtual public cRider {
public:
    void update(const tUberGrindCmd& cmd);
    void gainFocus(eControlState prev);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

#endif /* AI_CONTROL_UBERGRINDCONTROL_H */
