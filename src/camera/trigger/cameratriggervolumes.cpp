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
    float radius = GetMaxElement(Scale);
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
#ifdef SKIP_ASM
// Takes the point into the unit sphere the ellipse is scaled, turned and moved from, and tests its length.
bool cCTVolumeEllipse::containsPoint(const t4Vector& point)
{
    t4Matrix m;
    m.setIdentity();
    m = m.scale(t4Vector(1.0f / Scale.x, 1.0f / Scale.y, 1.0f / Scale.z, 1.0f));
    m.rotate(t4Vector::ZAxis, -Heading);
    m.rotate(t4Vector::YAxis, -Roll);
    m.rotate(t4Vector::XAxis, -Pitch);
    m.translate(t4Vector(t3Vector(-Pos.x, -Pos.y, -Pos.z), 1.0f));
    t4Vector local = m * point;
    return local.x * local.x + local.y * local.y + local.z * local.z <= 1.0f;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", boundBox__12cCTVolumeBox);
#ifdef SKIP_ASM
tBoundBox cCTVolumeBox::boundBox() return box
{
    float radius = GetMaxElement(Scale);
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
#ifdef SKIP_ASM
// Takes the point into the box's frame (undoing the pitch, heading and position) and tests it against the six
// faces at +-Scale.
bool cCTVolumeBox::containsPoint(const t4Vector& point)
{
    t4Matrix m;
    m.setIdentity();
    m.rotate(t4Vector::XAxis, -Pitch);
    m.rotate(t4Vector::ZAxis, -Heading);
    m.translate(t4Vector(t3Vector(-Pos.x, -Pos.y, -Pos.z), 1.0f));
    t4Vector local = m * point;
    local.w = 1.0f;
    t4Vector low = local - t4Vector(t3Vector(-Scale.x, -Scale.y, -Scale.z), 1.0f);
    t4Vector high = local - t4Vector(Scale, 1.0f);
    static t4Vector axes[3] = { t4Vector::XAxis, t4Vector::YAxis, t4Vector::ZAxis };
    for (int i = 0; i < 3; i++) {
        float distance = axes[i] * -1.0f * low;
        if (distance > 0.0f) {
            return false;
        }
        distance = axes[i] * high;
        if (distance > 0.0f) {
            return false;
        }
    }
    return true;
}
#endif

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

INCLUDE_ASM("camera/trigger/cameratriggervolumes", GetMaxElement__FRC8t3Vector);
#ifdef SKIP_ASM
float GetMaxElement(const t3Vector& v)
{
    return v.x > v.y ? (v.x > v.z ? v.x : v.z) : (v.y > v.z ? v.y : v.z);
}
#endif
