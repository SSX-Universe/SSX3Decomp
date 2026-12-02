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
#include "ai/riderhandler.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "intersect/bxnash.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("ai/motion/wipeoutmotion", __14cWipeoutMotioni);
#ifdef SKIP_ASM
cWipeoutMotion::cWipeoutMotion() : BoardSphereTree(0)
{
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", _$_14cWipeoutMotion);
#ifdef SKIP_ASM
cWipeoutMotion::~cWipeoutMotion()
{
    delete BoardSphereTree;
}
#endif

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
#ifdef SKIP_ASM
// Collides the loose board with the terrain: pushes it out, then either bounces it (spinning it at random when it
// has nearly stopped turning) or stops it where it lies.
void cWipeoutMotion::func_00137138()
{
    if (!UseBoardOrientation) {
        return;
    }
    updateBoardSphereTree();
    tIntersectInfo info;
    cWorldRider test(BoardSphereTree, true);
    tBoundBox box(test.boxMin, test.boxMax);
    BoardIntersectBox = box;
    float depth = SSXApp->getGame()->getNash()->terrainIntersect(test, info, 0);
    if (depth < 0.0f) {
        return;
    }
    t4Vector push = 1.1f * info.Inorm * depth;
    BoardOrientation.P += push;
    BoardSphereTree->ApplyOffset(push);
    box = BoardIntersectBox; // not used again
    BoardIntersectBox.MinPoint += push;
    BoardIntersectBox.MaxPoint += push;
    float into = -info.Inorm * BoardVelocity;
    if (into >= 555.55554f || info.Inorm.z < 0.8f) { // kph2cps(20) in the PSP build
        float extra = into * 0.5f;
        if (extra < 27.777779f) { // kph2cps(1)
            extra = 27.777779f;
        }
        t4Vector bounce = info.Inorm * (into + extra);
        BoardVelocity += bounce;
        if (info.Inst) {
            cInstanceNode* node = info.Inst->m_pActiveNode;
            if (node) {
                node->applyForce(info, bounce * (static_cast<float>(cAppMan::getAppMan()->getTimerHz()) * -0.05f));
            }
        }
        BoardAngVelocity *= 0.85f;
        if (~BoardAngVelocity < deg2rad(720.0f)) {
            float pitch = AIfrand(-EA::Math::kPi / 2.0f, EA::Math::kPi / 2.0f);
            float heading = AIfrand(-EA::Math::kPi, EA::Math::kPi);
            float sinPitch, cosPitch, sinHeading, cosHeading;
            EA::Math::fSinCos(pitch, sinPitch, cosPitch);
            EA::Math::fSinCos(heading, sinHeading, cosHeading);
            float rate = AIfrand(45.0f, 180.0f);
            t4Vector spin = t4Vector(cosPitch * sinHeading, cosPitch * cosHeading, sinPitch, 0.0f) * deg2rad(rate);
            BoardAngVelocity += spin;
        }
    } else {
        if (info.Inst) {
            cInstanceNode* node = info.Inst->m_pActiveNode;
            if (node) {
                node->applyForce(info, BoardVelocity * (static_cast<float>(cAppMan::getAppMan()->getTimerHz()) * 0.05f));
            }
        }
        BoardVelocity = t4Vector::Zero;
        BoardAngVelocity = t4Vector::Zero;
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", updateBoardSphereTree__14cWipeoutMotion);
#ifdef SKIP_ASM
// Puts four spheres along the loose board, with a bounding sphere at its centre.
void cWipeoutMotion::updateBoardSphereTree()
{
    t4Vector points[4];
    float radii[4] = {20.0f, 20.0f, 20.0f, 20.0f};
    const tPose& pose = AnimModel->SkelPoses[BoardChildSkelIndex];
    float scale = AnimModel->ScaleVect.x;
    t4Vector axis = reinterpret_cast<const tquat&>(pose.Q).getXAxis() * scale;
    points[0] = pose.P + axis * 70.0f;
    points[1] = pose.P + axis * 30.0f;
    points[2] = pose.P - axis * 30.0f;
    points[3] = pose.P - axis * 70.0f;
    BoardSphereTree->Update(4, points, radii, pose.P, AnimModel->ScaleVect.x * 90.0f);
}
#endif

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
#ifdef SKIP_ASM
// Keeps the flying rider out of the terrain. Meeting the ground slowly enough lands the wipeout on it; otherwise the
// speed into the terrain is removed and a new flight is predicted.
void cWipeoutMotion::resolveAirMotion()
{
    tIntersectInfo info;
    cWorldRider test(SphereTree, !isHuman());
    float depth = OverlapList->terrainIntersect(test, info, WallHint);
    if (depth >= 0.0f) {
        tIntersectInfo ground;
        float height = intersectGround(ground, info.Inorm);
        float speed = 0.0f;
        float dist = 0.0f;
        if (height >= 0.4f) {
            speed = Velocity * ground.Inorm;
            dist = (Orientation.P - ground.Ipos) * ground.Inorm;
        }
        if (height >= 0.4f && speed <= 0.0f && dist <= 10.0f) {
            AirPredictor->land(Orientation.P, Velocity);
            RiderHandler->func_00111AA0(ground.Ipos, ground.Inorm, ground.Stype, speed);
            RiderHandler->impact(Velocity);
            GroundVelocity = ground.Ivel;
            GroundNormal = ground.Inorm;
            SurfaceType = static_cast<eSurfaceType>(ground.Stype);
            SurfacePos = ground.Ipos;
            SnowOffset = (Orientation.P - ground.Ipos) * GroundNormal;
            t4Vector push = GroundNormal * -speed;
            Velocity += push;
            if (ground.Inst) {
                cInstanceNode* node = ground.Inst->m_pActiveNode;
                if (node) {
                    node->applyForce(ground, -push * static_cast<float>(cAppMan::getAppMan()->getTimerHz()));
                }
            }
            float below = (Orientation.P - ground.Ipos) * ground.Inorm;
            if (below < 0.0f) {
                moveFromCollision(ground.Inorm * -below);
            }
            WipeoutMotionState = 0;
        } else {
            t4Vector out = 1.1f * info.Inorm * depth;
            moveFromCollision(out);
            if (height < 0.0f || ground.Inorm * info.Inorm < 0.9f) {
                float into = info.Inorm * Velocity;
                if (into < 0.0f) {
                    Velocity -= info.Inorm * into;
                }
            }
            AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 3333.3335f); // kph2cps(120) in the PSP build
        }
    }
    updateBoundBox(0);
    checkObjectCollisions(0);
    checkOpponentCollisions();
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", stepGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveGroundMotion__14cWipeoutMotion);
#ifdef SKIP_ASM
// Keeps the sliding rider out of the terrain and bounces the velocity off it; leaving the ground goes airborne.
void cWipeoutMotion::resolveGroundMotion()
{
    tIntersectInfo info;
    cWorldRider test(SphereTree, true);
    test.useRejectNormal = true;
    test.rejectNormal = GroundNormal;
    float depth = OverlapList->terrainIntersect(test, info, WallHint);
    if (depth >= 0.0f) {
        float dot = GroundNormal * info.Inorm;
        if (dot > -0.9999f) {
            if (dot < 0.0f) {
                info.Inorm = !(info.Inorm - GroundNormal * dot);
            }
            if (info.Inst) {
                cInstanceNode* node = info.Inst->m_pActiveNode;
                if (node) {
                    node->updateIntersectInfo(info);
                }
            }
            t4Vector push = 1.1f * info.Inorm * depth;
            moveFromCollision(push);
            t4Vector relVel = Velocity - info.Ivel;
            float speed = -info.Inorm * relVel;
            if (speed >= 0.0f) {
                float bounce = bracket(27.777779f, speed * 0.5f, 555.55554f); // kph2cps(1) and kph2cps(20)
                Velocity += info.Inorm * (speed + bounce);
            }
        }
    }
    updateBoundBox(0);
    checkObjectCollisions(0);
    checkOpponentCollisions();
    if (ForceNaturalAir) {
        ForceNaturalAir = false;
        WipeoutMotionState = 1;
    }
    if (~Velocity < 50.0f) {
        Velocity = t4Vector::Zero;
    }
}
#endif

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
            PatchUV.x = info.u;
            PatchUV.y = info.v;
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
