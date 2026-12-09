#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016FBB8", limitPoint__15cCTBoundObjLineR8t4Vector);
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
