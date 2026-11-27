#include "common.h"
#include "ai/control/handplantcontrol.h"
#include "intersect/intersectinfo.h"
#include "object/spline3d.h"

INCLUDE_ASM("ai/control/handplantcontrol", gainFocus__17cHandplantControl13eControlState);

INCLUDE_ASM("ai/control/handplantcontrol", init__17cHandplantControlfRC14tIntersectInfob);
#ifdef SKIP_ASM
void cHandplantControl::init(float enterSec, const tIntersectInfo& info, bool isToeside)
{
    EnterSec = enterSec;
    HandplantType = isToeside ? kHT_TS : kHT_HS;
    IsMissedHandplant = ~Velocity > 2222.2222f; // kph2cps(80) in the PSP build
    IsRailSpline = info.Spline != 0 && (info.Spline->m_iFlags & 1);
}
#endif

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

INCLUDE_ASM("ai/control/handplantcontrol", playHandplantAnim__17cHandplantControl14eHandplantModeQ222cHandplantControlState14eHandplantType);

