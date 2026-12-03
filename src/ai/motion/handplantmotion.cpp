#include "common.h"
#include "replay/frameptr.h"
#include "ai/motion/handplantmotion.h"
#include "path/pathsys.h"
#include "ai/airpredictor.h"
#include "animation/animmodel.h"
#include "intersect/intersectinfo.h"
#include "object/spline3d.h"

INCLUDE_ASM("ai/motion/handplantmotion", gainFocus__16cHandplantMotion12eMotionState);
#ifdef SKIP_ASM
// Sets the rider's velocity to reach the spline point in the time taken to enter the handplant.
void cHandplantMotion::gainFocus(eMotionState prev)
{
    Velocity = (SplinePos - Orientation.P) / EnterSec;
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", init__16cHandplantMotionfRC14tIntersectInfo);
#ifdef SKIP_ASM
// Starts a handplant at the intersection point: records the approach, picks toeside or heelside, and works out
// the rotation that stands the rider up across the spline, as a rate over the entry time.
void cHandplantMotion::init(float enterSec, const tIntersectInfo& info)
{
    InitPos = Orientation.P;
    ExitVel = t4Vector::Zero;
    SplineDir = info.Inorm;
    SplinePos = info.Ipos;
    ApproachDir = !(SplinePos - AnimModel->getSkelPose()[HeadSkelIndex].P);
    EnterSec = enterSec;
    ElapsedSec = 0.0f;
    InitTangentSpeed = Velocity * SplineDir;
    IsRailSpline = info.Spline != 0 && (info.Spline->m_iFlags & 1);

    // Stand the rider up (PSP: tquat::setAxisAngle, then a multiply).
    tquat target;
    static_cast<t4Vector&>(target) = Orientation.Q;
    tquat rotation;
    t4Vector axis;
    axis = getUp() % t4Vector::ZAxis;
    float len = ~axis;
    if (len > 0.001f) {
        axis /= len;
        float sine;
        float cosine;
        EA::Math::fSinCos(EA::Math::fASin(len <? 1.0f) * 0.5f, sine, cosine); // <?: EA::Math::fMin does not match
        rotation = tQuaternion(cosine, sine * axis.x, sine * axis.y, sine * axis.z);
        target = rotation * target;
    }

    // Turn the board across the spline.
    t4Vector side = target.getXAxis();
    t4Vector flatDir = SplineDir;
    flatDir.z = 0.0f;
    t4Vector dir = !flatDir;
    IsToeside = dir * side < 0.0f;
    if (IsToeside) {
        dir *= -1.0f;
    }
    if (IsRidingFakie) {
        IsToeside = !IsToeside;
    }
    axis = side % dir;
    len = ~axis;
    if (len > 0.001f) {
        axis /= len;
        float sine;
        float cosine;
        EA::Math::fSinCos(EA::Math::fASin(len <? 1.0f) * 0.5f, sine, cosine); // <?: EA::Math::fMin does not match
        rotation = tQuaternion(cosine, sine * axis.x, sine * axis.y, sine * axis.z);
        target = rotation * target;
    }

    // The turn from the current orientation (PSP: tquat::invert, then tquat::getAngleAxis, both inlined here;
    // the PS2 acos is pi/2 - asin).
    tQuaternion inverse(Orientation.Q.w, Orientation.Q.x, Orientation.Q.y, Orientation.Q.z);
    inverse.x = -inverse.x;
    inverse.y = -inverse.y;
    inverse.z = -inverse.z;
    rotation = target * tquat(inverse);
    if (rotation.w > 0.0f) {
        SnapRotationRate = (EA::Math::kPi / 2.0f - EA::Math::fASin(rotation.w <? 1.0f)) * 2.0f;
        if (SnapRotationRate >= 0.00001f) {
            SnapRotationAxis =
                t4Vector(rotation.x, rotation.y, rotation.z, 0.0f) / EA::Math::fSin(SnapRotationRate * 0.5f);
        } else {
            SnapRotationAxis = t4Vector::XAxis;
        }
    } else {
        SnapRotationRate = (EA::Math::kPi / 2.0f - EA::Math::fASin(-(rotation.w >? -1.0f))) * 2.0f;
        if (SnapRotationRate >= 0.00001f) {
            SnapRotationAxis =
                t4Vector(rotation.x, rotation.y, rotation.z, 0.0f) / EA::Math::fSin(SnapRotationRate * -0.5f);
        } else {
            SnapRotationAxis = t4Vector::XAxis;
        }
    }
    SnapRotationRate /= EnterSec;
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", loseFocus__16cHandplantMotion12eMotionState);
#ifdef SKIP_ASM
void cHandplantMotion::loseFocus(eMotionState next)
{
    calcExitVel();
    setVelocity(ExitVel);
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", step__16cHandplantMotion);
#ifdef SKIP_ASM
// Moves the rider onto the spline point and turns it while entering the handplant, then holds it there and runs
// the air predictor along the exit velocity so the rider can line up with the landing.
void cHandplantMotion::step()
{
    float dt = TimeWarp * (1.0f / 60.0f);
    ElapsedSec += dt;
    if (ElapsedSec <= EnterSec) {
        float t = ElapsedSec / EnterSec;
        t = t * (t - 2.0f);
        Orientation.P = t * (InitPos - SplinePos) + InitPos;
        Orientation.P.w = 1.0f;
        // The PSP calls tquat::setAxisAngle; retail builds the quaternion with the w-first constructor and
        // copies it.
        float sine;
        float cosine;
        EA::Math::fSinCos(SnapRotationRate * dt * 0.5f, sine, cosine);
        tquat rotation;
        rotation = tQuaternion(cosine, sine * SnapRotationAxis.x, sine * SnapRotationAxis.y, sine * SnapRotationAxis.z);
        Orientation.Q = rotation * Orientation.Q;
    } else {
        Orientation.P = SplinePos;
        Velocity = t4Vector::Zero;
        if (ExitVel == t4Vector::Zero) {
            if (calcExitVel()) {
                AirPredictorPos = SplinePos + 5.0f * t4Vector::ZAxis;
                AirPredictorVel = ExitVel;
                AirPredictor->startLaunchIntoAir(AirPredictorPos, AirPredictorVel, kph2cps(120.0f));
                for (int i = 0; i < 8 || !AirPredictor->isSimDone(); i++) {
                    AirPredictor->updateFlightPath(1.0f / 60.0f, AirPredictorPos, AirPredictorVel);
                }
            }
        } else if (AirPredictor->isSimDone()) {
            if (AirPredictor->getLandNormal() * ExitVel > 0.0f) {
                alignRiderAxis(AirPredictor->getLandNormal(), AirPredictor->getLandVelocity(), TimeWarp * 2.0f,
                               TimeWarp * deg2rad(380.0f));
            }
        } else {
            AirPredictor->updateFlightPath(1.0f / 60.0f, AirPredictorPos, AirPredictorVel);
        }
    }
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", resolve__16cHandplantMotion);
#ifdef SKIP_ASM
void cHandplantMotion::resolve()
{
    updateBoundBox(0);
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", calcExitVel__16cHandplantMotion);
#ifdef SKIP_ASM
// Sets the velocity the rider leaves the handplant with, for the exit mode the handplant control picked.
// Returns false if the mode has no exit.
bool cHandplantMotion::calcExitVel()
{
    if (ExitVel != t4Vector::Zero) {
        return true;
    }
    if (HandplantMode == kHM_TransitionReflect) {
        t4Vector side = !(t4Vector::ZAxis % SplineDir);
        float tangentSpeed = InitTangentSpeed * 0.7f;
        float sideSpeed = kph2cps(IsRailSpline ? 15.0f : 2.0f);
        if (ApproachDir * side < 0.0f) {
            sideSpeed = -sideSpeed;
        }
        ExitVel = tangentSpeed * SplineDir - sideSpeed * side;
        ExitVel.z = kph2cps(IsRailSpline ? 10.0f : 0.0f);
        return true;
    } else if (HandplantMode == kHM_ExitBalanceThrough) {
        t4Vector side = !(SplineDir % t4Vector::ZAxis);
        if (side * ApproachDir < 0.0f) {
            side *= -1.0f;
        }
        ExitVel = kph2cps(IsRailSpline ? 15.0f : 5.0f) * side;
        ExitVel.z = kph2cps(IsRailSpline ? 5.0f : 0.0f);
        return true;
    } else if (HandplantMode == kHM_ExitBalanceReflect) {
        t4Vector side = !(SplineDir % t4Vector::ZAxis);
        if (side * ApproachDir > 0.0f) {
            side *= -1.0f;
        }
        ExitVel = kph2cps(IsRailSpline ? 15.0f : 5.0f) * side;
        ExitVel.z = kph2cps(IsRailSpline ? 5.0f : 0.0f);
        return true;
    } else if (HandplantMode == kHM_ExitBalanceCenter) {
        ExitVel = kph2cps(30.0f) * SplineDir;
        ExitVel.z += kph2cps(15.0f);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", writeToReplayFrame__16cHandplantMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cHandplantMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cHandplantMotionState*>(this)), sizeof(cHandplantMotionState));
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", readFromReplayFrame__16cHandplantMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cHandplantMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cHandplantMotionState*>(this)), sizeof(cHandplantMotionState));
}
#endif
