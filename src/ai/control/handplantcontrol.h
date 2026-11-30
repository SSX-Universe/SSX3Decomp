#ifndef AI_CONTROL_HANDPLANTCONTROL_H
#define AI_CONTROL_HANDPLANTCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

class cReplayFramePtr;

struct tIntersectInfo;

struct tHandplantCmd;

// The handplant control's saved state (PSP names, 4-byte bool). Size 0x14.
class cHandplantControlState {
public:
    // PSP names.
    enum eHandplantType {
        kHT_HS = 0, // heelside
        kHT_TS = 1, // toeside
    };

    /* 0x00 */ float EnterSec;
    /* 0x04 */ float CurBalance;
    /* 0x08 */ bool IsMissedHandplant;
    /* 0x0C */ bool IsRailSpline;
    /* 0x10 */ eHandplantType HandplantType;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x20 on the PS2 (without cRider).
class cHandplantControl : public cHandplantControlState, virtual public cRider {
public:
    void update(const tHandplantCmd& cmd);
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
    void init(float enterSec, const tIntersectInfo& info, bool isToeside);
    void playHandplantAnim(eHandplantMode mode, cHandplantControlState::eHandplantType type);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
};

#endif /* AI_CONTROL_HANDPLANTCONTROL_H */
