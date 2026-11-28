#include "common.h"
#include "ai/motion/groundmotion.h"
#include "eamath.h"
#include "vector.h"
#include "be/be.h"
#include "be/beintstat.h"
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

INCLUDE_ASM("ai/motion/groundmotion", getSnowForce__13cGroundMotionPC9tSurfDatafff);
#ifdef SKIP_ASM
float cGroundMotion::getSnowForce(const tSurfData* surfData, float depth, float depthSpeed, float arg3)
{
    float force;
    if (depth > 0.0f) {
        force = surfData->Gravity * (depth * -0.033333f);
        if (depthSpeed > 0.0f) {
            force -= surfData->PowderDamping * depthSpeed;
        }
    } else if (depth > -PowderDepth1G) {
        force = -surfData->Gravity * depth / PowderDepth1G;
        force -= surfData->PowderDamping * depthSpeed;
    } else {
        depth = -PowderDepth3G >? depth;
        force = surfData->Gravity * (1.0f - (depth + PowderDepth1G) * 2.0f / (PowderDepth3G - PowderDepth1G));
        force -= surfData->PowderDamping * depthSpeed;
    }
    AudioPressure = (-depth / PowderDepth3G) >? 0.0f;
    return force;
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", getBoostForce__13cGroundMotionPC9tSurfData);

INCLUDE_ASM("ai/motion/groundmotion", getSlipForce__13cGroundMotionPC9tSurfDataff);

INCLUDE_ASM("ai/motion/groundmotion", getDigForce__13cGroundMotionPC9tSurfDatafff);
#ifdef SKIP_ASM
// The dig force's speed curve, in km/h (unnamed; see docs/unnamed_symbols.md).
extern const t2Vector* D_004A1140;

// The sideways push of a dug-in edge. Zero unless the edge and the lean have opposite signs.
float cGroundMotion::getDigForce(const tSurfData* surfData, float edge, float speed, float lean)
{
    if (edge < 0.0f && lean > 0.0f) {
        edge *= lean;
    } else if (edge > 0.0f && lean < 0.0f) {
        edge *= -lean;
    } else {
        return 0.0f;
    }
    float speedKph = EA::Math::fAbs(speed) * 0.036f;
    edge *= cfmGraphEval(D_004A1140, speedKph);
    edge *= -surfData->Dig;
    // The result isn't used.
    static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
        ->getEdgingAttrib(AIIndex, mForcedAttribLevel);
    // Boost weakens the push. Retail loads the 1.0f before the test.
    float one = 1.0f;
    if (BoostWarp > 0.0f) {
        edge *= one / (BoostWarp * 4.0086374f + one);
    }
    return edge;
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", setupGroundVectors__13cGroundMotionR14tIntersectInfoRf);

INCLUDE_ASM("ai/motion/groundmotion", step__13cGroundMotion);

INCLUDE_ASM("ai/motion/groundmotion", resolve__13cGroundMotion);

INCLUDE_ASM("ai/motion/groundmotion", loseFocus__13cGroundMotion12eMotionState);
#ifdef SKIP_ASM
void cGroundMotion::loseFocus(eMotionState next)
{
    {
        cRider* rider = this;
        rider->BoardAlign.Terminus = 0.0f;
        rider->BoardAlign.Rate = 3.0f * (1.0f / 60.0f);
    }
    {
        cRider* rider = this;
        rider->TiltBwd.Terminus = 0.0f;
        rider->TiltBwd.Rate = 3.0f * (1.0f / 60.0f);
    }
    {
        cRider* rider = this;
        rider->KneeOffset.Terminus = 0.0f;
        rider->KneeOffset.Rate = 100.0f * (1.0f / 60.0f);
    }
    if (AITickOnLoseFocus == -1) {
        AITickOnLoseFocus = AITick() - 500;
    } else {
        AITickOnLoseFocus = AITick();
    }
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", checkWallCollisions__13cGroundMotion);

