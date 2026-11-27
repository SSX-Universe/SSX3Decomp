#include "common.h"
#include "eamath.h"
#include "ai/control/prewindcontrol.h"

INCLUDE_ASM("ai/control/prewindcontrol", gainFocus__15cPrewindControl13eControlState);
#ifdef SKIP_ASM
// D_0043D788: the prewind animation table setupPrewind picks from.
extern const tAIAnimID D_0043D788[];

void cPrewindControl::gainFocus(eControlState prev)
{
    cRider* rider = this;
    rider->AnimLean.Terminus = 0.0f;
    rider->AnimLean.Rate = 1.0f / 30.0f;
    setupPrewind(D_0043D788);
}
#endif

INCLUDE_ASM("ai/control/prewindcontrol", loseFocus__15cPrewindControl13eControlState);
#ifdef SKIP_ASM
void cPrewindControl::loseFocus(eControlState next)
{
}
#endif

INCLUDE_ASM("ai/control/prewindcontrol", update__15cPrewindControlRC11tPrewindCmd);

INCLUDE_ASM("ai/control/prewindcontrol", setupPrewind__15cPrewindControlPC9tAIAnimID);

INCLUDE_ASM("ai/control/prewindcontrol", getFlipSpinInputAng__C15cPrewindControlRb);
#ifdef SKIP_ASM
// The direction of the prewind stick; inputs under a tenth count as centred.
float cPrewindControl::getFlipSpinInputAng(bool& noInput) const
{
    float flip = PrewindFlip.Value;
    float spin = PrewindSpin.Value;
    if (EA::Math::fAbs(flip) < 0.1f) {
        flip = 0.0f;
    }
    if (EA::Math::fAbs(spin) < 0.1f) {
        spin = 0.0f;
    }
    noInput = flip == 0.0f && spin == 0.0f;
    return noInput ? 0.0f : EA::Math::fATan2(flip, spin);
}
#endif

