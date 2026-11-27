#include "common.h"
#include "ai/motion/wipeoutmotion.h"
#include "ai/airpredictor.h"
#include "animation/animmodel.h"

INCLUDE_ASM("ai/motion/wipeoutmotion", gainFocus__14cWipeoutMotion12eMotionState);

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
// 96.83%: retail reloads the cRider pointer after the VU0 scale (docs/problematic_functions.md)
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

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveAirMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", stepGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00138960);

