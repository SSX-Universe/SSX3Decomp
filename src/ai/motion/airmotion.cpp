#include "common.h"
#include "ai/motion/airmotion.h"
#include "ai/rider.h"
#include "ai/airpredictor.h"
#include "ai/rideranim.h"
#include "ai/riderhandler.h"
#include "animation/animmodel.h"
#include "intersect/intersectinfo.h"
#include "intersect/overlaplist.h"
#include "intersect/riderspheretree.h"
#include "intersect/worldrider.h"
#include "intersect/worldinttypes.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "object/instancenode.h"
#include "replay/frameptr.h"
#include "util/surfprop.h"
#include "_Unknown/cSurfPropCache.h"
#include "object/instancenode.h"
#include "eamath.h"

#ifdef SKIP_ASM
// The matrix's third row (t4mat::getZAxis in the PSP build).
static inline t4Vector zAxis(const t4Matrix& m) { return *reinterpret_cast<const t4Vector*>(m.Unknown00[2]); }

// An air spin adjustment of more than five degrees is under way.
static inline bool isAirAdjusting(float adjust) { return EA::Math::fAbs(adjust) > deg2rad(5.0f); }
#endif

INCLUDE_ASM("ai/motion/airmotion", gainFocus__10cAirMotion12eMotionState);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(eMotionState prev)
{
    IsLandVelAlign = prev == MS_Handplant;
    AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 3333.3335f);
}
#endif

INCLUDE_ASM("ai/motion/airmotion", loseFocus__10cAirMotion12eMotionState);
#ifdef SKIP_ASM
void cAirMotion::loseFocus(eMotionState next)
{
}
#endif

INCLUDE_ASM("ai/motion/airmotion", step__10cAirMotion);
#ifdef SKIP_ASM
// 98.58%, see docs/problematic_functions.md.
// Follows the predicted flight, and before a landing turns the rider to meet the landing surface in time.
void cAirMotion::step()
{
    updateWind();
    AirPredictor->updateFlightPath(TimeWarp * (1.0f / 60.0f), Orientation.P, Velocity);
    GroundNormal = zAxis(RiderRoot);
    GroundVelocity = t4Vector::Zero;
    if (AirPredictor->isSimDone()) {
        const tSurfData* surface = SSXApp->getGame()->getSurfPropCache()->getSurfData(
            static_cast<eSurfaceType>(AirPredictor->GuessLandSurface));
        bool alignSurface = false;
        short flags = AirPredictor->SurfaceFlags;
        if (flags != -1) {
            alignSurface = flags & 8;
        }
        if (AirPredictor->GuessLandSurface != 0x12 && !surface->IsResetSurface && alignSurface) {
            float timeLeft = AirPredictor->getAirTimeLeft();
            float timeWarp = TimeWarp;
            float blend;
            if (timeLeft >= 1.0f / 60.0f) {
                blend = timeWarp / timeLeft;
            } else {
                blend = timeWarp * (1.0f / (1.0f / 60.0f));
            }
            float maxAngle = TimeWarp * deg2rad(80.0f);
            if (getControlState() == CS_Spin && isAirAdjusting(RiderHandler->AirAdjSpin)) {
                alignRiderAxis(AirPredictor->getLandNormal(), t4Vector::Zero, blend, maxAngle);
            } else if (AirPredictor->getLandNormal().z < 0.3f || IsLandVelAlign) {
                t4Vector direction = AirPredictor->getLandVelocity();
                t4Vector front = *reinterpret_cast<const t4Vector*>(Transform.Unknown00[1]);
                if (direction * front < 0.0f) {
                    direction *= -1.0f;
                }
                alignRiderAxis(AirPredictor->getLandNormal(), direction, blend, maxAngle);
            } else {
                alignRiderAxis(AirPredictor->getLandNormal(), t4Vector::Zero, blend, maxAngle);
            }
        }
    }
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/motion/airmotion", resolve__10cAirMotion);

INCLUDE_ASM("ai/motion/airmotion", intersectBoard__10cAirMotionR14tIntersectInfo);
#ifdef SKIP_ASM
// 84.45%, see docs/problematic_functions.md.
float cAirMotion::intersectBoard(tIntersectInfo& info)
{
    tPose& board = AnimModel->getSkelPose()[BoardRootSkelIndex];
    t4Vector axis = zAxis(RiderRoot);
    cWorldLine line(board.P - axis * 200.0f, board.P + axis * 200.0f, (30.0f + 200.0f) * 0.5f / 200.0f,
                    static_cast<tIntPrecision>(2));
    float depth = OverlapList->terrainIntersect(line, info, LineHint);
    if (depth >= 0.0f && info.Inst) {
        cInstanceNode* node = info.Inst->m_pActiveNode;
        if (node) {
            node->updateIntersectInfo(info);
        }
    }
    return depth;
}
#endif

INCLUDE_ASM("ai/motion/airmotion", chooseFakieLandAnim__10cAirMotionf);
#ifdef SKIP_ASM
void cAirMotion::chooseFakieLandAnim(float spinSpeed)
{
    if (spinSpeed < -(80.0f * (100000.0f / 3600.0f))) { // 80 km/h
        RiderAnim->play(static_cast<tAIAnimID>(0x41), false, -1.0f);
        SpinAngVel = 0.0f;
    } else {
        RiderAnim->play(static_cast<tAIAnimID>(0x40), false, -1.0f);
    }
}
#endif

INCLUDE_ASM("ai/motion/airmotion", chooseLandAnim__10cAirMotionf);
#ifdef SKIP_ASM
void cAirMotion::chooseLandAnim(float spinSpeed)
{
    if (spinSpeed < -(80.0f * (100000.0f / 3600.0f))) { // 80 km/h
        RiderAnim->play(static_cast<tAIAnimID>(0x3F), false, -1.0f);
        SpinAngVel = 0.0f;
    } else if (SpinAngVel < -deg2rad(180.0f)) {
        RiderAnim->play(static_cast<tAIAnimID>(0x42), false, -1.0f);
    } else if (SpinAngVel > deg2rad(180.0f)) {
        RiderAnim->play(static_cast<tAIAnimID>(0x43), false, -1.0f);
    } else if (spinSpeed < -(45.0f * (100000.0f / 3600.0f))) { // 45 km/h
        RiderAnim->play(static_cast<tAIAnimID>(0x3E), false, -1.0f);
    } else {
        RiderAnim->play(static_cast<tAIAnimID>(0x3D), false, -1.0f);
    }
}
#endif

INCLUDE_ASM("ai/motion/airmotion", checkTerrainCollisions__10cAirMotionR8t4Vector);
#ifdef SKIP_ASM
// 90.48%, see docs/problematic_functions.md.
// Like cGroundMotion::checkWallCollisions for an airborne rider: pushes the rider out of terrain it flies into
// and bounces its velocity off it. Gives the surface normal in normal.
bool cAirMotion::checkTerrainCollisions(t4Vector& normal)
{
    if (getControlState() == CS_Reset) {
        return false;
    }
    tIntersectInfo info;
    cWorldRider test(SphereTree, !isHuman());
    test.useRejectNormal = true;
    test.rejectNormal = zAxis(RiderRoot);
    float depth = OverlapList->terrainIntersect(test, info, WallHint);
    if (depth < 0.0f) {
        return false;
    }
    t4Vector push = 1.1f * info.Inorm * depth;
    moveFromCollision(push);
    float speed = -info.Inorm * Velocity;
    if (speed < 0.0f) {
        return false;
    }
    t4Vector direct = !Velocity;
    float bounce = speed * 0.05f;
    if (bounce < 27.777779f) { // kph2cps(1) in the PSP build
        bounce = 27.777779f;
    }
    Velocity += info.Inorm * (speed + bounce);
    updateOrientationImplicit();
    tCollideInfo collide;
    collide.Pos = info.Ipos;
    collide.Direct = direct;
    collide.Reflect = info.Inorm;
    collide.Vel = speed;
    reactToCollision(collide, static_cast<eSurfaceType>(info.Stype));
    normal = info.Inorm;
    return true;
}
#endif

INCLUDE_ASM("ai/motion/airmotion", writeToReplayFrame__10cAirMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("ai/motion/airmotion", readFromReplayFrame__10cAirMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
}
#endif
