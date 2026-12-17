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
int get_camspline(char** src, cCTSpline*& spline)
{
    spline = new ("Camera Trigger Spline", 0, 0) cCTSpline;
    int size = get_t3Vector(src, spline->pos());
    size += get_t3Vector(src, spline->scale());
    size += get_float(src, spline->heading());
    size += get_float(src, spline->pitch());
    size += get_float(src, spline->roll());
    size += get_t3Vector(src, spline->Point[0]);
    size += get_t3Vector(src, spline->Point[1]);
    size += get_t3Vector(src, spline->Point[2]);
    size += get_t3Vector(src, spline->Point[3]);
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", getBoundaryPointClosestTo__9cCTVolumeRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector cCTVolume::getBoundaryPointClosestTo(const t4Vector& pos, const float tolerance_cm)
{
    t4Vector center = boundBox().getCenter();
    float scale = 2.0f;
    t4Vector delta = pos - center;
    t4Vector outer = pos;
    t4Vector inner = center;
    while (containsPoint(outer)) {
        inner = outer;
        t4Vector step = delta * scale;
        outer = center + step;
        scale += scale;
    }
    int steps = static_cast<int>(logf(~(outer - inner) / tolerance_cm)) + 1;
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
    minPoint.Vector.X = low.Vector.X;
    minPoint.Vector.Y = low.Vector.Y;
    minPoint.Vector.Z = low.Vector.Z;
    minPoint.Vector.W = 1.0f;
    t4Vector maxPoint;
    t3Vector high = Pos + extent;
    maxPoint.Vector.X = high.Vector.X;
    maxPoint.Vector.Y = high.Vector.Y;
    maxPoint.Vector.Z = high.Vector.Z;
    maxPoint.Vector.W = 1.0f;
    box.MinPoint = minPoint;
    box.MaxPoint = maxPoint;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", containsPoint__16cCTVolumeEllipseRC8t4Vector);
#ifdef SKIP_ASM
// Takes the point into the unit sphere the ellipse is scaled, turned and moved from, and tests its length.
bool cCTVolumeEllipse::containsPoint(const t4Vector& pt)
{
    t4Matrix mat;
    mat.setIdentity();
    mat = mat.scale(t4Vector(1.0f / Scale.Vector.X, 1.0f / Scale.Vector.Y, 1.0f / Scale.Vector.Z, 1.0f));
    mat.rotate(t4Vector::ZAxis, -Heading);
    mat.rotate(t4Vector::YAxis, -Roll);
    mat.rotate(t4Vector::XAxis, -Pitch);
    mat.translate(t4Vector(t3Vector(-Pos.Vector.X, -Pos.Vector.Y, -Pos.Vector.Z), 1.0f));
    t4Vector transPt = mat * pt;
    return transPt.Vector.X * transPt.Vector.X + transPt.Vector.Y * transPt.Vector.Y + transPt.Vector.Z * transPt.Vector.Z <= 1.0f;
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
    minPoint.Vector.X = low.Vector.X;
    minPoint.Vector.Y = low.Vector.Y;
    minPoint.Vector.Z = low.Vector.Z;
    minPoint.Vector.W = 1.0f;
    t4Vector maxPoint;
    t3Vector high = Pos + extent;
    maxPoint.Vector.X = high.Vector.X;
    maxPoint.Vector.Y = high.Vector.Y;
    maxPoint.Vector.Z = high.Vector.Z;
    maxPoint.Vector.W = 1.0f;
    box.MinPoint = minPoint;
    box.MaxPoint = maxPoint;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", containsPoint__12cCTVolumeBoxRC8t4Vector);
#ifdef SKIP_ASM
// Takes the point into the box's frame (undoing the pitch, heading and position) and tests it against the six
// faces at +-Scale.
bool cCTVolumeBox::containsPoint(const t4Vector& pt)
{
    t4Matrix m;
    m.setIdentity();
    m.rotate(t4Vector::XAxis, -Pitch);
    m.rotate(t4Vector::ZAxis, -Heading);
    m.translate(t4Vector(t3Vector(-Pos.Vector.X, -Pos.Vector.Y, -Pos.Vector.Z), 1.0f));
    t4Vector local = m * pt;
    local.Vector.W = 1.0f;
    t4Vector low = local - t4Vector(t3Vector(-Scale.Vector.X, -Scale.Vector.Y, -Scale.Vector.Z), 1.0f);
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
int get_camvolume(char** src, cCTVolume*& vol)
{
    unsigned int type;
    int size = get_uint(src, type);
    switch (type) {
    case eCTVolumeEllipse: {
        cCTVolumeEllipse* ellipse = new ("Camera Sphere Trigger", 0, 0) cCTVolumeEllipse;
        size += get_cCTVolumeEllipse(src, *ellipse);
        vol = ellipse;
        break;
    }
    case eCTVolumeBox: {
        cCTVolumeBox* box = new ("Camera Box Trigger", 0, 0) cCTVolumeBox;
        size += get_cCTVolumeBox(src, *box);
        vol = box;
        break;
    }
    default:
        *src -= size;
        return 0;
    }
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_cCTVolumeEllipse__FPPcR16cCTVolumeEllipse);
#ifdef SKIP_ASM
int get_cCTVolumeEllipse(char** src, cCTVolumeEllipse& ellipse)
{
    ellipse.Type = eCTVolumeEllipse;
    int size = get_t3Vector(src, ellipse.pos());
    size += get_t3Vector(src, ellipse.scale());
    size += get_float(src, ellipse.heading());
    size += get_float(src, ellipse.pitch());
    size += get_float(src, ellipse.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_cCTVolumeBox__FPPcR12cCTVolumeBox);
#ifdef SKIP_ASM
int get_cCTVolumeBox(char** src, cCTVolumeBox& box)
{
    box.Type = eCTVolumeBox;
    int size = get_t3Vector(src, box.pos());
    size += get_t3Vector(src, box.scale());
    size += get_float(src, box.heading());
    size += get_float(src, box.pitch());
    size += get_float(src, box.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", GetMaxElement__FRC8t3Vector);
#ifdef SKIP_ASM
float GetMaxElement(const t3Vector& vec)
{
    return vec.Vector.X > vec.Vector.Y ? (vec.Vector.X > vec.Vector.Z ? vec.Vector.X : vec.Vector.Z) : (vec.Vector.Y > vec.Vector.Z ? vec.Vector.Y : vec.Vector.Z);
}
#endif
