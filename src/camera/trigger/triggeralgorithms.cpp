#ifdef SKIP_ASM
#pragma implementation "cameraalgorithms.h"
#endif

#ifdef SKIP_ASM
// The unit that holds the out-of-line copies of the header's inlines.
#pragma implementation "cameratriggervolumes.h"
#pragma implementation "cameratriggeractions.h"
#endif

#include "common.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "camera/cameraalgorithms.h"
#include "util/comm/commendian.h"
#include "bx/memman.h"
#include "eamath.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include <math.h>
#include "camera/cameraalgorithms.h"
#include "camera/trigger/cameratriggeractions.h"
#include "camera/trigger/cameratriggerman.h"
#include "intersect/nashquery.h"
#include "worldpainter/worldpainterlayer.h"

#include "confman/cfm_sav.h"

#ifdef SKIP_ASM
// The unit's own file static: a region type with every bit set (layer 0xFF, id 0xFFFFFF), the same as
// animation/gameanimmap's. No source name; a descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);

cCameraTriggerMan gCamTriggerMan;
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __17cTriggerAlgorithm);
#ifdef SKIP_ASM
cTriggerAlgorithm::cTriggerAlgorithm()
{
    PitchMultiplier = 0.8f;
    HeadingAdjustRate = 10.3f;
    PitchAdjustRate = 1.1f;
    HeadingLookRate = 5.0f;
    PitchLookRate = 10.0f;
    HeightOffset = 70.0f;
    IdealDist = 400.0f;
    PitchOffset = 20.0f;
    LeadDistance = 0.0f;
    Position = t4Vector::Origin;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_TRIGGER_GENERIC; // the PSP's eCamAlgoType
    Heading = 0.0f;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_17cTriggerAlgorithm);
#ifdef SKIP_ASM
cTriggerAlgorithm::~cTriggerAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", snap__17cTriggerAlgorithmi);
#ifdef SKIP_ASM
// 99.07%: one float load is scheduled earlier (see docs/problematic_functions.md).
void cTriggerAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        t4Vector pos;
        t4Vector dir;
        t4Vector look;
        pos = Target->getPosition();
        dir = Target->getFront();
        pos += t4Vector::ZAxis * HeightOffset;
        pos += dir * LeadDistance;
        Heading = minradian(EA::Math::fATan2(dir.Vector.Y, dir.Vector.X));
        Pitch = minradian(EA::Math::fATan2(dir.Vector.Z, ~t2Vector(dir)) * -PitchMultiplier + deg2rad(-PitchOffset));
        float sinH, cosH, sinP, cosP;
        EA::Math::fSinCos(Heading, sinH, cosH);
        EA::Math::fSinCos(-Pitch, sinP, cosP);
        look.Vector.X = cosP * cosH;
        look.Vector.Y = cosP * sinH;
        look.Vector.Z = -sinP;
        look.Vector.W = 0.0f;
        Position = pos - look * IdealDist;
        update();
    }
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", snapCurrent__17cTriggerAlgorithm);
#ifdef SKIP_ASM
void cTriggerAlgorithm::snapCurrent()
{
    snap(Target->getRider()->getAIIndex());
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", update__17cTriggerAlgorithm);
#ifdef SKIP_ASM
void cTriggerAlgorithm::update()
{
    t4Vector focus = Target->getPosition();
    t4Vector velocity = Target->getVelocity();
    t4Vector front = Target->getFront();
    focus += t4Vector::ZAxis * HeightOffset;
    focus += front * LeadDistance;
    CamTargetPos = focus;

    t4Vector toFocus = focus - Position;
    float heading = EA::Math::fATan2(toFocus.Vector.Y, toFocus.Vector.X);
    float wantHeading = EA::Math::fATan2(front.Vector.Y, front.Vector.X);
    float newHeading = heading + minradian(minradian(wantHeading) - heading) * HeadingAdjustRate * (1.0f / 60.0f);

    float length = ~toFocus;
    float distError = IdealDist - length;
    float dist;
    if (EA::Math::fAbs(distError) > 5000.0f) {
        dist = length + distError;
    } else {
        // Retail's factor is one ulp below 0.0072f; no simple expression gives it.
        float rate = ~velocity * 0.0071999994f + 8.0f;
        if (rate >= 20.0f) {
            dist = length + distError * rate * (1.0f / 60.0f);
        } else {
            dist = length + distError * (1.0f / 3.0f);
        }
    }

    float pitch = EA::Math::fATan2(-toFocus.Vector.Z, ~t2Vector(toFocus));
    float wantPitch = EA::Math::fATan2(front.Vector.Z, ~t2Vector(front));
    float newPitch = pitch + (minradian(wantPitch * -PitchMultiplier + deg2rad(PitchOffset)) - pitch) * PitchAdjustRate *
                                 (1.0f / 60.0f);

    float sinH, cosH, sinP, cosP;
    EA::Math::fSinCos(newHeading, sinH, cosH);
    EA::Math::fSinCos(newPitch, sinP, cosP);
    t4Vector look;
    look.Vector.X = cosP * cosH;
    look.Vector.Y = cosP * sinH;
    look.Vector.Z = -sinP;
    look.Vector.W = 0.0f;
    Position = focus - look * dist;

    t4Vector toTarget = focus - Position;
    Heading += minradian(EA::Math::fATan2(toTarget.Vector.Y, toTarget.Vector.X) - Heading) * HeadingLookRate * (1.0f / 60.0f);
    Pitch += (EA::Math::fATan2(toTarget.Vector.Z, ~t2Vector(toTarget)) - Pitch) * PitchLookRate * (1.0f / 60.0f);
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", getPose__17cTriggerAlgorithm);
#ifdef SKIP_ASM
tPose cTriggerAlgorithm::getPose()
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(Position);
    mat.rotate(t4Vector::YAxis, -Pitch);
    mat.rotate(t4Vector::ZAxis, Heading);
    return tPose(mat);
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __17cBoundedAlgorithm);
#ifdef SKIP_ASM
cBoundedAlgorithm::cBoundedAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_TRIGGER_BOUNDED; // the PSP's eCamAlgoType
    BoundAction = 0;
    LeadDistance = 0.0f;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_17cBoundedAlgorithm);
#ifdef SKIP_ASM
cBoundedAlgorithm::~cBoundedAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", update__17cBoundedAlgorithm);
#ifdef SKIP_ASM
void cBoundedAlgorithm::update()
{
    IdealDist = BoundAction->IdealDist;
    HeightOffset = BoundAction->HeightOffset;
    PitchOffset = BoundAction->PitchOffset;
    View = BoundAction->FieldOfView;
    LeadDistance = BoundAction->LeadDistance;
    t4Vector target = BoundAction->TargetType == eCTTargetPoint
                          ? t4Vector(BoundAction->TargetPoint, 1.0f)
                          : Target->getPosition() + LeadDistance * Target->getFront() + t4Vector::ZAxis * HeightOffset;
    CamTargetPos = target;
    BoundAction->BoundObj->limitPoint(Position);
    t4Vector dir = target - Position;
    Heading = EA::Math::fATan2(dir.Vector.Y, dir.Vector.X);
    Pitch = EA::Math::fATan2(dir.Vector.Z, ~t2Vector(dir));
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", snap__17cBoundedAlgorithmi);
#ifdef SKIP_ASM
void cBoundedAlgorithm::snap(int subjectID)
{
    if (Target->getRider()->getAIIndex() == subjectID) {
        t4Vector target = BoundAction->TargetType == eCTTargetPoint
                              ? t4Vector(BoundAction->TargetPoint, 1.0f)
                              : Target->getPosition() + LeadDistance * Target->getFront() +
                                    t4Vector::ZAxis * HeightOffset;
        IdealDist = BoundAction->IdealDist;
        HeightOffset = BoundAction->HeightOffset;
        PitchOffset = BoundAction->PitchOffset;
        View = BoundAction->FieldOfView;
        LeadDistance = BoundAction->LeadDistance;
        cTriggerAlgorithm::snap(subjectID);
        BoundAction->BoundObj->limitPoint(Position);
        t4Vector dir = target - Position;
        Heading = EA::Math::fATan2(dir.Vector.Y, dir.Vector.X);
        Pitch = EA::Math::fATan2(dir.Vector.Z, ~t2Vector(dir));
    }
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", snapCurrent__17cBoundedAlgorithm);
#ifdef SKIP_ASM
void cBoundedAlgorithm::snapCurrent()
{
    snap(Target->getRider()->getAIIndex());
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00174808__Fie);
#ifdef SKIP_ASM
int func_00174808(int value, ...)
{
    return value;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", helpX__Q34nash5privyt11QueryHelper3Z23CameraCollisionCallbackZ23CameraCollisionCallbackZ9tBoundBoxRC23CameraCollisionCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template void nash::privy::QueryHelper<CameraCollisionCallback, CameraCollisionCallback, tBoundBox>::helpX(
    const CameraCollisionCallback& crossingcallback, const CameraCollisionCallback& insidecallback,
    const tBoundBox& box, const nash::Cell* cell, const nash::CellKey& key);
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00175A20);
#ifdef SKIP_ASM
// The static initialiser and destroyer, which GCC builds from the region type above, cfm_sav.h's colours and
// gCamTriggerMan. Its symbol and its two stubs (func_00176A28, func_00176A48) get these names through
// config/static_inits.txt.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00176270__FP16cCameraAlgorithmi);
#ifdef SKIP_ASM
// Uncalled copy of cCameraAlgorithm's deleting destructor (docs/problematic_functions.md: second copies).
void func_00176270(cCameraAlgorithm* algorithm, int flags)
{
    algorithm->cCameraAlgorithm::~cCameraAlgorithm();
    if (flags & 1) {
        ::operator delete(algorithm);
    }
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762A0__Fv);
#ifdef SKIP_ASM
void func_001762A0() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762A8__Fv);
#ifdef SKIP_ASM
void func_001762A8() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762B0__Fv);
#ifdef SKIP_ASM
void func_001762B0() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762B8__Fv);
#ifdef SKIP_ASM
// Uncalled copy of a camera-base default (docs/unnamed_symbols.md).
float func_001762B8()
{
    return EA::Math::kPi / 4.0f;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762C8__Fv);
#ifdef SKIP_ASM
// Uncalled copy of cCameraAlgorithm::getTargetPos (docs/unnamed_symbols.md).
t4Vector func_001762C8()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762E0__Fv);
#ifdef SKIP_ASM
void func_001762E0() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762E8__Fv);
#ifdef SKIP_ASM
void func_001762E8() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_001762F0__FP16cCameraAlgorithmb);
#ifdef SKIP_ASM
// Uncalled copy of cCameraAlgorithm::updateAlgorithm, which just calls update() (second copies).
void func_001762F0(cCameraAlgorithm* algorithm, bool ignoreCollisions)
{
    algorithm->update();
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00176318__Fv);
#ifdef SKIP_ASM
void func_00176318() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00176320__Fv);
#ifdef SKIP_ASM
// Uncalled copy of a camera-base default that returns false (docs/unnamed_symbols.md).
int func_00176320()
{
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_16cScriptAlgorithm);
#ifdef SKIP_ASM
// Emitted from the header's inline destructor (#pragma implementation).
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", getTargetPos__16cScriptAlgorithm);
#ifdef SKIP_ASM
t4Vector cScriptAlgorithm::getTargetPos()
{
    return Target;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_22cScriptManualAlgorithm);
#ifdef SKIP_ASM
cScriptManualAlgorithm::~cScriptManualAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_21cScriptPointAlgorithm);
#ifdef SKIP_ASM
cScriptPointAlgorithm::~cScriptPointAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
cScriptTargetAlgorithm::~cScriptTargetAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", _$_24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
cScriptRelativeAlgorithm::~cScriptRelativeAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", setBoundAction__17cBoundedAlgorithmP19cCTActionBoundedCam);
#ifdef SKIP_ASM
// cBoundedAlgorithm::setBoundAction() is inline in cameraalgorithms.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", getBoundAction__17cBoundedAlgorithm);
#ifdef SKIP_ASM
// cBoundedAlgorithm::getBoundAction() is inline in cameraalgorithms.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00176438__FPC16cScriptAlgorithm);
#ifdef SKIP_ASM
// Uncalled copy of a one-line getter of the word at 0x18 (second copies); which inline it copies is not known.
cScriptCameraController* func_00176438(const cScriptAlgorithm* algorithm)
{
    return algorithm->Controller;
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", pos__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::pos() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", heading__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::heading() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", pitch__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::pitch() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", roll__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::roll() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", scale__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::scale() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __9cCTVolume);
#ifdef SKIP_ASM
// cCTVolume::cCTVolume() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __16cCTVolumeEllipse);
#ifdef SKIP_ASM
// cCTVolumeEllipse::cCTVolumeEllipse() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __12cCTVolumeBox);
#ifdef SKIP_ASM
// cCTVolumeBox::cCTVolumeBox() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", purge__9cCTAction);
#ifdef SKIP_ASM
void cCTAction::purge() {}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __18cCTBoundObjEllipse);
#ifdef SKIP_ASM
// cCTBoundObjEllipse::cCTBoundObjEllipse() is inline in cameratriggeractions.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __14cCTBoundObjBox);
#ifdef SKIP_ASM
// cCTBoundObjBox::cCTBoundObjBox() is inline in cameratriggeractions.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", __15cCTBoundObjLine);
#ifdef SKIP_ASM
// cCTBoundObjLine::cCTBoundObjLine() is inline in cameratriggeractions.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", point1__15cCTBoundObjLine);
#ifdef SKIP_ASM
t3Vector& cCTBoundObjLine::point1()
{
    return Point[0];
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", point2__15cCTBoundObjLine);
#ifdef SKIP_ASM
t3Vector& cCTBoundObjLine::point2()
{
    return Point[1];
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", limitPoint__16cCTBoundObjPointR8t4Vector);
#ifdef SKIP_ASM
void cCTBoundObjPoint::limitPoint(t4Vector& worldP)
{
    worldP = t4Vector(Pos.Vector.X, Pos.Vector.Y, Pos.Vector.Z, 1.0f);
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", purge__19cCTActionBoundedCam);
#ifdef SKIP_ASM
void cCTActionBoundedCam::purge()
{
    if (BoundObj) {
        operator delete(BoundObj);
    }
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", purge__15cCTActionSpline);
#ifdef SKIP_ASM
void cCTActionSpline::purge()
{
    if (Spline) {
        operator delete(Spline); // cCTSpline is only forward declared; it has no destructor
    }
}
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", descend__H1Z23CameraCollisionCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
// The out-of-line copy of nash.h's Cell::descend, emitted for the calls helpX leaves after inlining one level of
// it. An explicit instantiation here would stop that inlining (helpX then calls descend for each child).
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00176A28);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_ASM("camera/trigger/triggeralgorithms", func_00176A48);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$D$ stub for the static initialiser (named through config/static_inits.txt).
#endif
