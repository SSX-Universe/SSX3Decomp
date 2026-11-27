#include "common.h"
#include "ai/motion/groundmotion.h"
#include "ai/ai.h"
#include "animation/animmodel.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "_Unknown/cSurfPropCache.h"

INCLUDE_ASM("ai/motion/groundmotion", gainFocus__13cGroundMotion12eMotionState);
#ifdef SKIP_ASM
// A quick re-landing (at most 40 ticks after leaving the ground) costs speed, easing to no loss at 70 ticks.
void cGroundMotion::gainFocus(eMotionState prev)
{
    ChatterTime = 0.0f;
    float lengthScale = AnimModel->ScaleVect.x;
    const tSurfData* surfData = SSXApp->getGame()->getSurfPropCache()->getSurfData(SurfaceType);
    PowderDepth1G = lengthScale * surfData->PowderDepth1G;
    PowderDepth3G = lengthScale * surfData->PowderDepth3G;
    DampGroundNormal = GroundNormal;
    ForceNaturalAir = false;
    int tick = AITick();
    AITickOnGainFocus = tick;
    int ticksOffGround = tick - AITickOnLoseFocus;
    float speedFraction;
    if (ticksOffGround > 40) {
        speedFraction = (ticksOffGround - 40) * (0.3f / 30.0f) + 0.7f;
    } else {
        speedFraction = 0.7f;
    }
    Velocity *= speedFraction <? 1.0f;
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", func_0013C878);

INCLUDE_ASM("ai/motion/groundmotion", func_0013C948);

INCLUDE_ASM("ai/motion/groundmotion", func_0013CCF0);

INCLUDE_ASM("ai/motion/groundmotion", func_0013D028);

INCLUDE_ASM("ai/motion/groundmotion", func_0013D1B8);

INCLUDE_ASM("ai/motion/groundmotion", step__13cGroundMotion);

INCLUDE_ASM("ai/motion/groundmotion", resolve__13cGroundMotion);

INCLUDE_ASM("ai/motion/groundmotion", loseFocus__13cGroundMotion12eMotionState);

INCLUDE_ASM("ai/motion/groundmotion", func_0013F488);

