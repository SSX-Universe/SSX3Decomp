#include "common.h"
#include "ai/control/handplantcontrol.h"

INCLUDE_ASM("ai/control/handplantcontrol", gainFocus__17cHandplantControl13eControlState);

INCLUDE_ASM("ai/control/handplantcontrol", func_001329B0);

INCLUDE_ASM("ai/control/handplantcontrol", update__17cHandplantControlRC13tHandplantCmd);

INCLUDE_ASM("ai/control/handplantcontrol", loseFocus__17cHandplantControl13eControlState);
#ifdef SKIP_ASM
void cHandplantControl::loseFocus(eControlState next)
{
    HandplantMode = 0;
    cRider* rider = this;
    rider->HandplantBalance.Rate = 3.0f * (1.0f / 60.0f);
    rider->HandplantBalance.Terminus = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/handplantcontrol", func_00132FB8);

