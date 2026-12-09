#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016E560", limitPoint__18cCTBoundObjEllipseR8t4Vector);
#ifdef SKIP_ASM
// 99.37% (same behaviour): see docs/problematic_functions.md.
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
