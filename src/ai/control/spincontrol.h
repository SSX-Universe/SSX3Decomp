#ifndef AI_CONTROL_SPINCONTROL_H
#define AI_CONTROL_SPINCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"

struct tPose;

struct tSpinCmd;

// The spin control's saved state (PSP names). The PS2 has no CurrentUberVar (PSP 0x0C): gainFocus sets
// CurrentGrab to -1 at 0x08 and MaxSpinAngVel/MaxFlipAngVel at 0x38/0x3C. Size 0x58.
class cSpinControlState {
public:
    /* 0x00 */ int AirAdjState; // eAirAdjState in the PSP build
    /* 0x04 */ int GrabState; // eGrabState in the PSP build
    /* 0x08 */ int CurrentGrab;
    /* 0x0C */ int SpinState; // eSpinState in the PSP build
    /* 0x10 */ float DesFlip;
    /* 0x14 */ float DesSpin;
    /* 0x18 */ float CurFlip;
    /* 0x1C */ float CurSpin;
    /* 0x20 */ float TrickSpin;
    /* 0x24 */ float TrickFlip;
    /* 0x28 */ float AirAdjSpin;
    /* 0x2C */ float AirAdjFlip;
    /* 0x30 */ float TotalSpinAng;
    /* 0x34 */ float TotalFlipAng;
    /* 0x38 */ float MaxSpinAngVel;
    /* 0x3C */ float MaxFlipAngVel;
    /* 0x40 */ float FlipAxisWeight;
    /* 0x44 */ bool IsPartialLateSpin;
    /* 0x48 */ float DesSpinInputSec;
    /* 0x4C */ float DesFlipInputSec;
    /* 0x50 */ float FlipSpinInputAng; // kNoInputAng (1e30) when there is no input
    /* 0x54 */ float NullFlipSpinInputSec;
};

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state (0x58). Size 0x60 on the PS2 (without cRider).
class cSpinControl : public cSpinControlState, virtual public cRider {
public:
    void update(const tSpinCmd& cmd);
    void gainFocus(eControlState prev);
    void loseFocus(eControlState next);
    void applyFlipSpinAngle(tPose& pose);
    float calcFlipAxisWeight() const;
    bool isGrabPlaying(int grab, bool unknown);
    void predictSpinSec(float& unknown1, float& unknown2); // two times, through references
    void predictFlipSec(float& unknown1, float& unknown2);
    void initDesSpin(float flipInput, float spinInput);
    bool checkChangeFakieAir();
    bool isGrabHeld() const;
    bool isTweakHeld() const;
    bool isUberHeld() const;
    float getFlipSpinAng(bool& noInput) const;
    float getFlipSpinInputAng(bool& noInput) const;
    float getInvertScale() const;
    float getOffAxisScale() const;
};

#endif /* AI_CONTROL_SPINCONTROL_H */
