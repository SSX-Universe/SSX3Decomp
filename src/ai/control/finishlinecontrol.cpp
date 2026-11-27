#include "common.h"
#include "ai/control/finishlinecontrol.h"
#include "ai/ridermetrix.h"

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__18cFinishLineControl13eControlState);
#ifdef SKIP_ASM
// A speed limit for going straight into the finish stance, read from the small-data area (an uninitialised
// global, so set at runtime like the PSP's cfm_sav tunables). See docs/unnamed_symbols.md.
extern float D_004A4C8C;

void cFinishLineControl::gainFocus(eControlState prev)
{
    RiderMetrix->evReset(true);
    if (~Velocity > D_004A4C8C || SpinAngVel != 0.0f || GroundNormal.z < 0.8f) {
        FinishState = kFINISH_Brake;
    } else {
        FinishState = kFINISH_IntoStance;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__18cFinishLineControlRC14tFinishLineCmd);

