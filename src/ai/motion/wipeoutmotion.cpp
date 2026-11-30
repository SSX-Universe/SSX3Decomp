#include "common.h"
#include "eamath.h"
#include "ai/motion/wipeoutmotion.h"
#include "ai/airpredictor.h"
#include "intersect/riderspheretree.h"
#include "bx/memman.h"
#include "animation/animmodel.h"

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00136980);

INCLUDE_ASM("ai/motion/wipeoutmotion", _$_14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", gainFocus__14cWipeoutMotion12eMotionState);
#ifdef SKIP_ASM
// Starts a wipeout: on the ground the speed into the ground is removed, otherwise the rider is launched into the air.
void cWipeoutMotion::gainFocus(eMotionState prev)
{
    if (!BoardSphereTree) {
        BoardSphereTree = new ("BoardSphereTree", 0, 0) cRiderSphereTree;
    }
    BoardIntersectBox.MinPoint = Orientation.P;
    BoardIntersectBox.MaxPoint = Orientation.P;
    if (prev == MS_Ground) {
        Velocity -= GroundNormal * (Velocity * GroundNormal);
        WipeoutMotionState = 0;
    } else {
        WipeoutMotionState = 1;
        AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 3333.3335f);
    }
    ForceNaturalAir = false;
    SpinAngVel = 0.0f;
    FlipAngVel = 0.0f;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00136D40__14cWipeoutMotionRC8t4VectorT1RC5tPose);
#ifdef SKIP_ASM
void cWipeoutMotion::func_00136D40(const t4Vector& velocity, const t4Vector& angVelocity, const tPose& orientation)
{
    BoardOrientation = orientation;
    UseBoardOrientation = true;
    BoardAngVelocity = angVelocity;
    BoardVelocity = velocity;
    if (WipeoutMotionState == 0) {
        BoardVelocity -= GroundNormal * (GroundNormal * velocity);
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", throwRider__14cWipeoutMotionRC8t4VectorT1);
#ifdef SKIP_ASM
void cWipeoutMotion::throwRider(const t4Vector& velocity, const t4Vector& angVelocity)
{
    RiderAngVelocity = angVelocity;
    Velocity = velocity;
    if (WipeoutMotionState == 0) {
        Velocity -= GroundNormal * (GroundNormal * velocity);
    } else {
        AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 3333.3335f); // kph2cps(120) in the PSP build
    }
    ForceNaturalAir = false;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", step__14cWipeoutMotion);
#ifdef SKIP_ASM
void cWipeoutMotion::step()
{
    func_00136F30();
    if (WipeoutMotionState == 0) {
        stepGroundMotion();
    } else {
        stepAirMotion();
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", resolve__14cWipeoutMotion);
#ifdef SKIP_ASM
void cWipeoutMotion::resolve()
{
    func_00137138();
    if (WipeoutMotionState == 0) {
        resolveGroundMotion();
    } else {
        resolveAirMotion();
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", loseFocus__14cWipeoutMotion12eMotionState);
#ifdef SKIP_ASM
void cWipeoutMotion::loseFocus(eMotionState next)
{
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00136F30__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00137138__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00137550);

INCLUDE_ASM("ai/motion/wipeoutmotion", stepAirMotion__14cWipeoutMotion);
#ifdef SKIP_ASM
// Follows the predicted flight, turns the rider to line up with the landing, and damps the spin.
void cWipeoutMotion::stepAirMotion()
{
    float timeStep = TimeWarp * (1.0f / 60.0f);
    AirPredictor->updateFlightPath(timeStep, Orientation.P, Velocity);
    if (AirPredictor->isSimDone()) {
        float timeLeft = AirPredictor->getAirTimeLeft();
        // Never divides by less than one tick (retail multiplies by 1 / (1 / 60) there).
        float blend = TimeWarp;
        if (timeLeft >= 1.0f / 60.0f) {
            blend /= timeLeft;
        } else {
            blend *= 1.0f / (1.0f / 60.0f);
        }
        alignRiderAxis(AirPredictor->getLandNormal(), AirPredictor->getLandVelocity(), blend,
                       TimeWarp * deg2rad(380.0f));
    }
    RiderAngVelocity *= 1.0f - timeStep * 1.5f;
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveAirMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", stepGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", intersectGround__14cWipeoutMotionR14tIntersectInfoRC8t4Vector);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00138AD8);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00138B10);
