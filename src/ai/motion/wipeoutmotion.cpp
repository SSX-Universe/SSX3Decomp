#include "common.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "ai/motion/wipeoutmotion.h"
#include "ai/airpredictor.h"
#include "intersect/riderspheretree.h"
#include "bx/memman.h"
#include "animation/animmodel.h"
#include "object/instancenode.h"
#include "world/worldcache.h"
#include "intersect/worldinttypes.h"
#include "intersect/worldrider.h"
#include "intersect/overlaplist.h"
#include "intersect/intersectinfo.h"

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
#ifdef SKIP_ASM
// Looks for the ground along the axis, 200 either side of the rider, and takes the patch hit.
float cWipeoutMotion::intersectGround(tIntersectInfo& info, const t4Vector& axis)
{
    cRider* rider = this;
    cWorldLine line(rider->Orientation.P - axis * 200.0f, rider->Orientation.P + axis * 200.0f, (30.0f + 200.0f) * 0.5f / 200.0f,
                    static_cast<tIntPrecision>(2));
    float depth = OverlapList->terrainIntersect(line, info, LineHint);
    if (depth >= 0.0f) {
        if (info.Patch) {
            PatchRID = info.Patch->m_RID;
            PatchU = info.u;
            PatchV = info.v;
            SurfaceFlags = info.Patch->m_sSurfaceFlags;
        } else {
            PatchRID.m_ID = 0xFFFFFFFF;
        }
        if (info.Inst) {
            cInstanceNode* node = info.Inst->m_pActiveNode;
            if (node) {
                node->updateIntersectInfo(info);
            }
        }
    }
    return depth;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", writeToReplayFrame__14cWipeoutMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWipeoutMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cWipeoutMotionState*>(this)), sizeof(cWipeoutMotionState));
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", readFromReplayFrame__14cWipeoutMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWipeoutMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cWipeoutMotionState*>(this)), sizeof(cWipeoutMotionState));
}
#endif
