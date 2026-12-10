#include "common.h"
#include "eamath.h"
#include "camera/trigger/cameratriggerlist.h"
#include "bx/memman.h"
#include "camera/trigger/cameratriggeractions.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("camera/trigger/cameratriggeractions", limitPoint__18cCTBoundObjEllipseR8t4Vector);
#ifdef SKIP_ASM
// Pulls a point outside the ellipsoid onto its surface along the line to the centre (PSP
// cCTBoundObjEllipse::limitPoint): takes it into the unit sphere, normalises it there and takes it back.
void cCTBoundObjEllipse::limitPoint(t4Vector& point)
{
    t4Matrix m;
    m.setIdentity();
    m = m.scale(t4Vector(1.0f / Scale.x, 1.0f / Scale.y, 1.0f / Scale.z, 1.0f));
    m.rotate(t4Vector::ZAxis, -Heading);
    m.rotate(t4Vector::YAxis, -Roll);
    m.rotate(t4Vector::XAxis, -Pitch);
    m.translate(t4Vector(-Pos, 1.0f));
    t4Vector local = m * point;
    local.w = 0.0f;
    if (local.x * local.x + local.y * local.y + local.z * local.z < 1.0f) {
        return;
    }
    local = !local;
    local.w = 1.0f;
    m.setIdentity();
    m.translate(t4Vector(Pos, 1.0f));
    m.rotate(t4Vector::XAxis, Pitch);
    m.rotate(t4Vector::YAxis, Roll);
    m.rotate(t4Vector::ZAxis, Heading);
    m = m.scale(t4Vector(Scale, 1.0f));
    point = m * local;
    point.w = 1.0f;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", limitPoint__14cCTBoundObjBoxR8t4Vector);
#ifdef SKIP_ASM
// 96.62% (same behaviour): see docs/problematic_functions.md.
// Moves a point outside the box to the nearest point of the box (PSP cCTBoundObjBox::limitPoint): takes it into
// the box frame, clamps it to the faces at +-Scale and takes it back.
void cCTBoundObjBox::limitPoint(t4Vector& point)
{
    t4Matrix m;
    m.setIdentity();
    m.rotate(t4Vector::ZAxis, -Heading);
    m.rotate(t4Vector::YAxis, -Roll);
    m.rotate(t4Vector::XAxis, -Pitch);
    m.translate(t4Vector(t3Vector(-Pos.x, -Pos.y, -Pos.z), 1.0f));
    t4Vector local = m * point;
    local.w = 1.0f;
    t4Vector low = local - t4Vector(t3Vector(-Scale.x, -Scale.y, -Scale.z), 1.0f);
    t4Vector high = local - t4Vector(Scale, 1.0f);
    static t4Vector axes[3] = { t4Vector::XAxis, t4Vector::YAxis, t4Vector::ZAxis };
    for (int i = 0; i < 3; i++) {
        t4Vector n = -axes[i];
        float d = n * low;
        if (d > 0.0f) {
            local -= d * n;
        }
        d = axes[i] * high;
        if (d > 0.0f) {
            local -= d * axes[i];
        }
    }
    t4Matrix back;
    back.setIdentity();
    back.translate(t4Vector(Pos, 1.0f));
    back.rotate(t4Vector::XAxis, Pitch);
    back.rotate(t4Vector::YAxis, Roll);
    back.rotate(t4Vector::ZAxis, Heading);
    point = back * local;
    point.w = 1.0f;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", limitPoint__15cCTBoundObjLineR8t4Vector);
#ifdef SKIP_ASM
// Moves the point onto the line through the two end points, placed, turned and scaled like the object (PSP
// cCTBoundObjLine::limitPoint).
void cCTBoundObjLine::limitPoint(t4Vector& point)
{
    t4Matrix m;
    m.setIdentity();
    m.translate(t4Vector(Pos, 1.0f));
    m.rotate(t4Vector::XAxis, Pitch);
    m.rotate(t4Vector::YAxis, Roll);
    m.rotate(t4Vector::ZAxis, Heading);
    m = m.scale(t4Vector(Scale, 1.0f));
    t4Vector ends[2];
    ends[0] = m * t4Vector(Point[0], 1.0f);
    ends[1] = m * t4Vector(Point[1], 1.0f);
    t4Vector dir = ends[1] - ends[0];
    float t = ((point - ends[0]) * dir) / (dir * dir);
    point = ends[0] + dir * t;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", worldPoint1__15cCTBoundObjLine);
#ifdef SKIP_ASM
// The line's first end in world space: the point through the object's scale, rotation and position.
t4Vector cCTBoundObjLine::worldPoint1()
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(t4Vector(Pos, 1.0f));
    mat.rotate(t4Vector::XAxis, Pitch);
    mat.rotate(t4Vector::YAxis, Roll);
    mat.rotate(t4Vector::ZAxis, Heading);
    mat = mat.scale(t4Vector(Scale, 1.0f));
    return mat * t4Vector(Point[0], 1.0f);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", worldPoint2__15cCTBoundObjLine);
#ifdef SKIP_ASM
// The line's second end in world space: the point through the object's scale, rotation and position.
t4Vector cCTBoundObjLine::worldPoint2()
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(t4Vector(Pos, 1.0f));
    mat.rotate(t4Vector::XAxis, Pitch);
    mat.rotate(t4Vector::YAxis, Roll);
    mat.rotate(t4Vector::ZAxis, Heading);
    mat = mat.scale(t4Vector(Scale, 1.0f));
    return mat * t4Vector(Point[1], 1.0f);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", worldPoint__9cCTSplinei);
#ifdef SKIP_ASM
// Control point i in world space: the point through the object's scale, rotation and position.
t4Vector cCTSpline::worldPoint(int i)
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(t4Vector(Pos, 1.0f));
    mat.rotate(t4Vector::XAxis, Pitch);
    mat.rotate(t4Vector::YAxis, Roll);
    mat.rotate(t4Vector::ZAxis, Heading);
    mat = mat.scale(t4Vector(Scale, 1.0f));
    return mat * t4Vector(Point[i], 1.0f);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_camaction__FPPcRP9cCTAction);
#ifdef SKIP_ASM
// Reads an action's type, makes the action of that type, and reads it. Returns the bytes read.
int get_camaction(char** buffer, cCTAction*& action)
{
    unsigned int type;
    int size = get_uint(buffer, type);
    switch (static_cast<eCTActionType>(type)) {
    case eCTActionSwitchCam: {
        cCTActionSwitchCam* switchCam = new ("Camera Switch Action", 0, 0) cCTActionSwitchCam;
        size += get_cCTActionSwitchCam(buffer, *switchCam);
        action = switchCam;
        break;
    }
    case eCTActionBoundedCam: {
        cCTActionBoundedCam* boundedCam = new ("Camera Bound Action", 0, 0) cCTActionBoundedCam;
        size += get_cCTActionBoundedCam(buffer, *boundedCam);
        action = boundedCam;
        break;
    }
    case eCTActionSpline: {
        cCTActionSpline* spline = new ("Camera Spline Action", 0, 0) cCTActionSpline;
        size += get_cCTActionSpline(buffer, *spline);
        action = spline;
        break;
    }
    case eCTActionNone: {
        cCTActionNone* none = new ("Camera Action None", 0, 0) cCTActionNone;
        size += get_cCTActionNone(buffer, *none);
        action = none;
        break;
    }
    }
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTActionBoundedCam__FPPcR19cCTActionBoundedCam);
#ifdef SKIP_ASM
// Reads a bounded-camera action and returns the number of bytes read.
int get_cCTActionBoundedCam(char** buffer, cCTActionBoundedCam& action)
{
    action.Type = eCTActionBoundedCam;
    int size = 0;
    size += get_float(buffer, action.BlendTime);
    size += get_float(buffer, action.IdealDist);
    size += get_float(buffer, action.FieldOfView);
    size += get_float(buffer, action.HeightOffset);
    size += get_float(buffer, action.PitchOffset);
    size += get_float(buffer, action.LeadDistance);
    size += get_uint(buffer, reinterpret_cast<unsigned int&>(action.TargetType));
    size += get_t3Vector(buffer, action.TargetPoint);
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTActionSwitchCam__FPPcR18cCTActionSwitchCam);
#ifdef SKIP_ASM
int get_cCTActionSwitchCam(char** buffer, cCTActionSwitchCam& action)
{
    int size = 0;
    action.Type = eCTActionSwitchCam;
    size += get_float(buffer, action.BlendTime);
    size += get_uint(buffer, reinterpret_cast<unsigned int&>(action.SwitchType));
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTActionSpline__FPPcR15cCTActionSpline);
#ifdef SKIP_ASM
int get_cCTActionSpline(char** buffer, cCTActionSpline& action)
{
    int result = 0;
    action.Type = eCTActionSpline;
    result += get_float(buffer, action.BlendTime);
    result += get_float(buffer, action.FieldOfView);
    result += get_float(buffer, action.LeadDistance);
    result += get_float(buffer, action.Time);
    result += get_float(buffer, action.HeightOffset);
    return result;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTActionNone__FPPcR13cCTActionNone);
#ifdef SKIP_ASM
int get_cCTActionNone(char** buffer, cCTActionNone& action)
{
    action.Type = eCTActionNone;
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_camboundobj__FPPcRP11cCTBoundObj);
#ifdef SKIP_ASM
// Reads a bound's type, makes the bound of that type, and reads it. Returns the bytes read.
int get_camboundobj(char** src, cCTBoundObj*& obj)
{
    unsigned int objType;
    int size = get_uint(src, objType);
    switch (static_cast<eCTBoundObjType>(objType)) {
    case eCTBoundObjEllipse: {
        cCTBoundObjEllipse* ellipse = new ("Camera Ellipse BoundObj", 0, 0) cCTBoundObjEllipse;
        size += get_cCTBoundObjEllipse(src, *ellipse);
        obj = ellipse;
        break;
    }
    case eCTBoundObjBox: {
        cCTBoundObjBox* box = new ("Camera Box BoundObj", 0, 0) cCTBoundObjBox;
        size += get_cCTBoundObjBox(src, *box);
        obj = box;
        break;
    }
    case eCTBoundObjLine: {
        cCTBoundObjLine* line = new ("Camera Line BoundObj", 0, 0) cCTBoundObjLine;
        size += get_cCTBoundObjLine(src, *line);
        obj = line;
        break;
    }
    case eCTBoundObjPoint: {
        cCTBoundObjPoint* point = new ("Camera Point BoundObj", 0, 0) cCTBoundObjPoint;
        size += get_cCTBoundObjPoint(src, *point);
        obj = point;
        break;
    }
    }
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTBoundObjEllipse__FPPcR18cCTBoundObjEllipse);
#ifdef SKIP_ASM
// Reads the bounding object and returns the number of bytes read.
int get_cCTBoundObjEllipse(char** buffer, cCTBoundObjEllipse& boundObj)
{
    boundObj.Type = eCTBoundObjEllipse;
    int size = 0;
    size += get_t3Vector(buffer, boundObj.pos());
    size += get_t3Vector(buffer, boundObj.scale());
    size += get_float(buffer, boundObj.heading());
    size += get_float(buffer, boundObj.pitch());
    size += get_float(buffer, boundObj.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTBoundObjBox__FPPcR14cCTBoundObjBox);
#ifdef SKIP_ASM
int get_cCTBoundObjBox(char** buffer, cCTBoundObjBox& bound)
{
    bound.Type = eCTBoundObjBox;
    int size = get_t3Vector(buffer, bound.pos());
    size += get_t3Vector(buffer, bound.scale());
    size += get_float(buffer, bound.heading());
    size += get_float(buffer, bound.pitch());
    size += get_float(buffer, bound.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTBoundObjLine__FPPcR15cCTBoundObjLine);
#ifdef SKIP_ASM
// Reads the bounding object and returns the number of bytes read.
int get_cCTBoundObjLine(char** buffer, cCTBoundObjLine& boundObj)
{
    boundObj.Type = eCTBoundObjLine;
    int size = 0;
    size += get_t3Vector(buffer, boundObj.pos());
    size += get_t3Vector(buffer, boundObj.scale());
    size += get_float(buffer, boundObj.heading());
    size += get_float(buffer, boundObj.pitch());
    size += get_float(buffer, boundObj.roll());
    size += get_t3Vector(buffer, boundObj.Point[0]);
    size += get_t3Vector(buffer, boundObj.Point[1]);
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggeractions", get_cCTBoundObjPoint__FPPcR16cCTBoundObjPoint);
#ifdef SKIP_ASM
int get_cCTBoundObjPoint(char** buffer, cCTBoundObjPoint& boundObj)
{
    boundObj.Type = eCTBoundObjPoint;
    return get_t3Vector(buffer, boundObj.pos());
}
#endif
