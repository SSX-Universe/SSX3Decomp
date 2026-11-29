#ifdef SKIP_ASM
#pragma implementation "cameraalgorithms.h"
#endif

#ifdef SKIP_ASM
// The unit that holds the out-of-line copies of the header's inlines.
#pragma implementation "cameratriggervolumes.h"
#endif

#include "common.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "camera/cameraalgorithms.h"
#include "util/comm/commendian.h"
#include "bx/memman.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include <math.h>
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_camspline__FPPcRP9cCTSpline);
#ifdef SKIP_ASM
int get_camspline(char** buffer, cCTSpline*& spline)
{
    spline = new ("Camera Trigger Spline", 0, 0) cCTSpline;
    int size = get_t3Vector(buffer, spline->pos());
    size += get_t3Vector(buffer, spline->scale());
    size += get_float(buffer, spline->heading());
    size += get_float(buffer, spline->pitch());
    size += get_float(buffer, spline->roll());
    size += get_t3Vector(buffer, spline->Point[0]);
    size += get_t3Vector(buffer, spline->Point[1]);
    size += get_t3Vector(buffer, spline->Point[2]);
    size += get_t3Vector(buffer, spline->Point[3]);
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", getBoundaryPointClosestTo__9cCTVolumeRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector cCTVolume::getBoundaryPointClosestTo(const t4Vector& point, const float distance)
{
    t4Vector center = boundBox().getCenter();
    float scale = 2.0f;
    t4Vector delta = point - center;
    t4Vector outer = point;
    t4Vector inner = center;
    while (containsPoint(outer)) {
        inner = outer;
        t4Vector step = delta * scale;
        outer = center + step;
        scale += scale;
    }
    int steps = static_cast<int>(logf(~(outer - inner) / distance)) + 1;
    for (int i = 0; i < steps; i++) {
        t4Vector middle = (outer + inner) * 0.5f;
        if (containsPoint(middle)) {
            inner = middle;
        } else {
            outer = middle;
        }
    }
    return outer;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", boundBox__16cCTVolumeEllipse);
#ifdef SKIP_ASM
tBoundBox cCTVolumeEllipse::boundBox() return box
{
    float radius = func_001731C0(Scale);
    t3Vector extent(radius, radius, radius);
    t4Vector minPoint;
    t3Vector low = Pos - extent;
    minPoint.x = low.x;
    minPoint.y = low.y;
    minPoint.z = low.z;
    minPoint.w = 1.0f;
    t4Vector maxPoint;
    t3Vector high = Pos + extent;
    maxPoint.x = high.x;
    maxPoint.y = high.y;
    maxPoint.z = high.z;
    maxPoint.w = 1.0f;
    box.MinPoint = minPoint;
    box.MaxPoint = maxPoint;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", containsPoint__16cCTVolumeEllipseRC8t4Vector);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", boundBox__12cCTVolumeBox);
#ifdef SKIP_ASM
tBoundBox cCTVolumeBox::boundBox() return box
{
    float radius = func_001731C0(Scale);
    t3Vector extent(radius, radius, radius);
    t4Vector minPoint;
    t3Vector low = Pos - extent;
    minPoint.x = low.x;
    minPoint.y = low.y;
    minPoint.z = low.z;
    minPoint.w = 1.0f;
    t4Vector maxPoint;
    t3Vector high = Pos + extent;
    maxPoint.x = high.x;
    maxPoint.y = high.y;
    maxPoint.z = high.z;
    maxPoint.w = 1.0f;
    box.MinPoint = minPoint;
    box.MaxPoint = maxPoint;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", containsPoint__12cCTVolumeBoxRC8t4Vector);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_camvolume__FPPcRP9cCTVolume);
#ifdef SKIP_ASM
int get_camvolume(char** buffer, cCTVolume*& volume)
{
    unsigned int type;
    int size = get_uint(buffer, type);
    switch (type) {
    case eCTVolumeEllipse: {
        cCTVolumeEllipse* ellipse = new ("Camera Sphere Trigger", 0, 0) cCTVolumeEllipse;
        size += get_cCTVolumeEllipse(buffer, *ellipse);
        volume = ellipse;
        break;
    }
    case eCTVolumeBox: {
        cCTVolumeBox* box = new ("Camera Box Trigger", 0, 0) cCTVolumeBox;
        size += get_cCTVolumeBox(buffer, *box);
        volume = box;
        break;
    }
    default:
        *buffer -= size;
        return 0;
    }
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_cCTVolumeEllipse__FPPcR16cCTVolumeEllipse);
#ifdef SKIP_ASM
int get_cCTVolumeEllipse(char** buffer, cCTVolumeEllipse& volume)
{
    volume.Type = eCTVolumeEllipse;
    int size = get_t3Vector(buffer, volume.pos());
    size += get_t3Vector(buffer, volume.scale());
    size += get_float(buffer, volume.heading());
    size += get_float(buffer, volume.pitch());
    size += get_float(buffer, volume.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_cCTVolumeBox__FPPcR12cCTVolumeBox);
#ifdef SKIP_ASM
int get_cCTVolumeBox(char** buffer, cCTVolumeBox& volume)
{
    volume.Type = eCTVolumeBox;
    int size = get_t3Vector(buffer, volume.pos());
    size += get_t3Vector(buffer, volume.scale());
    size += get_float(buffer, volume.heading());
    size += get_float(buffer, volume.pitch());
    size += get_float(buffer, volume.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001731C0__FRC8t3Vector);
#ifdef SKIP_ASM
float func_001731C0(const t3Vector& v)
{
    return v.x > v.y ? (v.x > v.z ? v.x : v.z) : (v.y > v.z ? v.y : v.z);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __17cTriggerAlgorithm);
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
    AlgorithmType = static_cast<eCamAlgoType>(0x5A); // the PSP's eCamAlgoType
    Heading = 0.0f;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_17cTriggerAlgorithm);
#ifdef SKIP_ASM
cTriggerAlgorithm::~cTriggerAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", snap__17cTriggerAlgorithmi);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", snapCurrent__17cTriggerAlgorithm);
#ifdef SKIP_ASM
void cTriggerAlgorithm::snapCurrent()
{
    snap(Target->getRider()->getAIIndex());
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", update__17cTriggerAlgorithm);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", getPose__17cTriggerAlgorithm);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __17cBoundedAlgorithm);
#ifdef SKIP_ASM
cBoundedAlgorithm::cBoundedAlgorithm()
{
    AlgorithmType = static_cast<eCamAlgoType>(0x5B); // the PSP's eCamAlgoType
    BoundAction = 0;
    LeadDistance = 0.0f;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_17cBoundedAlgorithm);
#ifdef SKIP_ASM
cBoundedAlgorithm::~cBoundedAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", update__17cBoundedAlgorithm);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", snap__17cBoundedAlgorithmi);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", snapCurrent__17cBoundedAlgorithm);
#ifdef SKIP_ASM
void cBoundedAlgorithm::snapCurrent()
{
    snap(Target->getRider()->getAIIndex());
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00174808__Fie);
#ifdef SKIP_ASM
int func_00174808(int value, ...)
{
    return value;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", helpX__Q34nash5privyt11QueryHelper3Z23CameraCollisionCallbackZ23CameraCollisionCallbackZ9tBoundBoxRC23CameraCollisionCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00175A20);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176270);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762A0__Fv);
#ifdef SKIP_ASM
void func_001762A0() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762A8__Fv);
#ifdef SKIP_ASM
void func_001762A8() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762B0__Fv);
#ifdef SKIP_ASM
void func_001762B0() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762B8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762C8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762E0__Fv);
#ifdef SKIP_ASM
void func_001762E0() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762E8__Fv);
#ifdef SKIP_ASM
void func_001762E8() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762F0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176318__Fv);
#ifdef SKIP_ASM
void func_00176318() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176320);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_16cScriptAlgorithm);
#ifdef SKIP_ASM
// Emitted from the header's inline destructor (#pragma implementation).
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", getTargetPos__16cScriptAlgorithm);
#ifdef SKIP_ASM
t4Vector cScriptAlgorithm::getTargetPos()
{
    return Target;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_22cScriptManualAlgorithm);
#ifdef SKIP_ASM
cScriptManualAlgorithm::~cScriptManualAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_21cScriptPointAlgorithm);
#ifdef SKIP_ASM
cScriptPointAlgorithm::~cScriptPointAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
cScriptTargetAlgorithm::~cScriptTargetAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
cScriptRelativeAlgorithm::~cScriptRelativeAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", setBoundAction__17cBoundedAlgorithmP19cCTActionBoundedCam);
#ifdef SKIP_ASM
// cBoundedAlgorithm::setBoundAction() is inline in cameraalgorithms.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", getBoundAction__17cBoundedAlgorithm);
#ifdef SKIP_ASM
// cBoundedAlgorithm::getBoundAction() is inline in cameraalgorithms.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176438);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", pos__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::pos() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", heading__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::heading() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", pitch__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::pitch() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", roll__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::roll() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", scale__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::scale() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __9cCTVolume);
#ifdef SKIP_ASM
// cCTVolume::cCTVolume() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __16cCTVolumeEllipse);
#ifdef SKIP_ASM
// cCTVolumeEllipse::cCTVolumeEllipse() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __12cCTVolumeBox);
#ifdef SKIP_ASM
// cCTVolumeBox::cCTVolumeBox() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

