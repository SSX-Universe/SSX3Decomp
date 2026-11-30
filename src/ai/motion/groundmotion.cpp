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
#include "intersect/riderspheretree.h"
#include "intersect/worldrider.h"
#include "intersect/overlaplist.h"
#include "object/instancenode.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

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
#ifdef SKIP_ASM
// The forward push from boosting and from the surface's auto boost, weaker off the race courses and when the
// rider faces away from the path.
float cGroundMotion::getBoostForce(const tSurfData* surfData)
{
    float courseScale = 1.0f;
    bool offCourse = !isOnRaceCourse();
    if (offCourse) {
        courseScale = 0.4999951f;
    }
    if (Brake.Value != 0.0f || PostFinishSec >= 0.0f) {
        return 0.0f;
    }
    float force = 0.0f;
    float pathFactor = 0.0f;
    int flags;
    if (flags = SurfaceFlags, (flags & 0x10) != 0) { // PSP tIntersectInfo::isPatchBoostSurface
        pathFactor = 1.0f;
    } else {
        float maxAngle = deg2rad(90.0f);
        // PSP getHeading(), inlined.
        float angle = EA::Math::fAbs(minradian(EA::Math::fATan2(getFront().y, getFront().x) - PathHeading));
        if (angle < maxAngle) {
            pathFactor = 1.0f - angle * (1.0f / maxAngle);
        }
    }
    float scale = 1.0f;
    if (pathFactor <= 0.0f && offCourse) {
        scale = 0.0f;
    }
    float boost = BoostWarp * 0.1699713f;
    if (SpeedBoostSec > 0.0f) {
        boost = EA::Math::fMax(pathFactor * 5.5f, boost);
    }
    if (boost > 0.0f) {
        float edge = 0.07999998f - EA::Math::fAbs(Lean.Value);
        if (edge > 0.0f) {
            force += boost * edge * (SlipDir.z >= 0.0f ? SlipDir.z * 1052.7748f + 2350.0f : 2350.0f);
        }
    }
    float speedDiff = surfData->AutoBoostSpeed * courseScale * 27.777779f - ~Velocity; // kph2cps in the PSP build
    float accel = speedDiff < 1111.1111f ? speedDiff : 1111.1111f;
    if (accel > 0.0f) {
        // The result isn't used.
        static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
            ->getAccelerationAttrib(AIIndex, mForcedAttribLevel);
        float getGoing = RiderAnim->getCurrentAnimID(kSEQR_Body) == static_cast<tAIAnimID>(0x16) ? 0.2f : 0.0f;
        if (isOnHalfPipeCourse()) {
            accel *= EA::Math::fAbs(GroundNormal.z);
        }
        force += EA::Math::fMax(pathFactor, getGoing * 1.0004451f) * accel;
    }
    return scale * (surfData->AutoBoostFactor * force * courseScale + Crouch.Value * 56.41298f);
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", getSlipForce__13cGroundMotionPC9tSurfDataff);
#ifdef SKIP_ASM
// The friction against sideways slipping at slipSpeed, plus the braking drag. The last argument is unused.
float cGroundMotion::getSlipForce(const tSurfData* surfData, float slipSpeed, float arg2)
{
    float one = 1.0f;
    float brake = EA::Math::fAbs(Brake.Value);
    // The result isn't used.
    static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
        ->getSpeedAttrib(AIIndex, mForcedAttribLevel);
    float accelScale = one / (static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
                                      ->getAccelerationAttrib(AIIndex, mForcedAttribLevel) *
                                  0.31941402f +
                              one);
    float brakeScale = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
                               ->getBrakingAttrib(AIIndex, mForcedAttribLevel) *
                           0.46218693f +
                       one;
    // cps2kph in the PSP build.
    float friction = cfmGraphEval(surfData->SlipFriction, EA::Math::fAbs(slipSpeed) * 0.036f);
    // kph2cps(60) in the PSP build.
    float fast = bracket(0.0f, EA::Math::fAbs(slipSpeed) / 1666.6667f, 1.0f);
    friction *= one * (accelScale * (1.0f - fast) + one * fast);
    float flat = rampStep(0.1f, 0.2f, GroundNormal.z);
    float brakeFriction = flat * (brake * 3.0004208f) * brake * brakeScale;
    float brakeDrag = flat * (brake * 999.96f);
    float powder = 1.0f;
    if (SurfaceType == 2 || SurfaceType == 3 || SurfaceType == 13) {
        powder = 0.5f - SnowOffset / PowderDepth3G;
    }
    float rising = 1.0f;
    if (Velocity.z - GroundVelocity.z > 0.0f) {
        rising = 0.5999583f;
    }
    float fakie = 1.0f;
    if (IsRidingFakie != IsGoofyStance && BoostWarp == 0.0f) { // PSP getFakie()
        fakie = 1.1147289f;
    }
    float climb = 1.0f;
    if (slipSpeed > 0.0f && Velocity.z - GroundVelocity.z > 0.0f && SurfaceType == 13) {
        climb = 34.841446f;
    }
    return (-slipSpeed * powder * (friction + brakeFriction) * rising * fakie - brakeDrag) * climb;
}
#endif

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
#ifdef SKIP_ASM
void cGroundMotion::resolve()
{
    if (ForceNaturalAir) {
        applyJumpPop(-1.0f);
    } else {
        const tSurfData* surfData = SSXApp->getGame()->getSurfPropCache()->getSurfData(SurfaceType);
        int flags;
        if (SurfaceType == static_cast<eSurfaceType>(0x12)) {
            tCollideInfo collide;
            collide.Pos = Orientation.P;
            collide.Direct = !Velocity;
            collide.Reflect = GroundNormal;
            collide.Vel = 0.0f;
            flagEventWipeout(static_cast<tAIAnimID>(0x168), false, SurfaceType, collide);
        } else if (surfData->IsResetSurface || (flags = SurfaceFlags, (flags & 0x2) != 0)) { // PSP tIntersectInfo::isPatchResetSurface
            checkForReset(false, eAR_ResetSurface);
        }
    }
    updateBoundBox(0);
    SphereTree->sphMask = kOnGroundSphereMask; // PSP cRiderSphereTree::SetSphereMask
    checkWallCollisions();
    SphereTree->ClearSphereMask();
    checkObjectCollisions(0);
    checkOpponentCollisions();
    if (ForceNaturalAir && getMotionState() == MS_Ground) {
        setMotionState(MS_Air);
        gSSXAudio->Lift(this);
    }
    DampGroundNormal = !(DampGroundNormal + GroundNormal * 0.5f);
    float speed = ~Velocity;
    if (TerminalVelocity < speed) {
        Velocity *= TerminalVelocity / speed;
    }
    // PSP rampStep(0, kph2cps(120), speed); the inline's shape doesn't match here.
    float audioSpeed = 0.0f;
    float maxSpeed = 3333.3335f;
    if (speed >= 0.0f) {
        audioSpeed = 1.0f;
        if (speed <= maxSpeed) {
            audioSpeed = speed / maxSpeed;
        }
    }
    AudioSpeed = audioSpeed;
    AudioEdging = EA::Math::fAbs(Lean.Value);
    AudioBraking = EA::Math::fAbs(Brake.Value);
}
#endif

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
#ifdef SKIP_ASM
// Pushes the rider out of a wall it runs into and bounces its velocity off the wall.
void cGroundMotion::checkWallCollisions()
{
    if (getControlState() == CS_Reset) {
        return;
    }
    // A computer rider close to its path skips the test.
    if (!isHuman() && PathDistXY < 50.0f && EA::Math::fAbs(PathPos.z - Orientation.P.z) < 50.0f) {
        return;
    }
    tIntersectInfo info;
    cWorldRider test(SphereTree, !isHuman());
    test.useRejectNormal = true;
    test.rejectNormal = GroundNormal;
    float depth = OverlapList->terrainIntersect(test, info, WallHint);
    if (depth < 0.0f) {
        return;
    }
    if (info.Inst) {
        cInstanceNode* node = info.Inst->m_pActiveNode;
        if (node) {
            node->updateIntersectInfo(info);
        }
    }
    float dot = GroundNormal * info.Inorm;
    if (dot < -0.9999f) {
        return;
    }
    if (dot < 0.0f) {
        info.Inorm = !(info.Inorm - GroundNormal * dot);
    }
    t4Vector push = 1.1f * info.Inorm * depth;
    moveFromCollision(push);
    t4Vector relVel = Velocity - info.Ivel;
    float speed = -info.Inorm * relVel;
    if (speed < 0.0f) {
        return;
    }
    t4Vector direct = !relVel;
    float bounce = speed * 0.05f;
    if (bounce < 27.777779f) { // kph2cps(1) in the PSP build
        bounce = 27.777779f;
    }
    Velocity += info.Inorm * (speed + bounce);
    turnFromCollision(info);
    updateOrientationImplicit();
    tCollideInfo collide;
    collide.Pos = info.Ipos;
    collide.Direct = direct;
    collide.Reflect = info.Inorm;
    collide.Vel = speed;
    reactToCollision(collide, static_cast<eSurfaceType>(info.Stype));
    cAudioInterface::bxAudio()->WallCollision(this);
}
#endif

