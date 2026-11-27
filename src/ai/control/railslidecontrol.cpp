#include "common.h"
#include "ai/control/railslidecontrol.h"

INCLUDE_ASM("ai/control/railslidecontrol", gainFocus__17cRailslideControl13eControlState);
#ifdef SKIP_ASM
void cRailslideControl::gainFocus(eControlState prev)
{
    RSpinAngle = 0.0f;
    JumpHeldSec = 0.0f;
    PrevGrindHeld = -1;
    cRider* rider = this;
    rider->AnimLean.Rate = 4.0f * (1.0f / 60.0f);
    rider->AnimLean.Terminus = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", update__17cRailslideControlRC13tRailslideCmd);

INCLUDE_ASM("ai/control/railslidecontrol", loseFocus__17cRailslideControl13eControlState);
#ifdef SKIP_ASM
void cRailslideControl::loseFocus(eControlState next)
{
    cRider* rider = this;
    rider->AnimRailBalance.Terminus = 0.0f;
    rider->AnimRailBalance.Rate = 4.0f * (1.0f / 60.0f);
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", func_00132060);

INCLUDE_ASM("ai/control/railslidecontrol", func_00132620);

INCLUDE_ASM("ai/control/railslidecontrol", func_001326C8);

INCLUDE_ASM("ai/control/railslidecontrol", func_00132770);

