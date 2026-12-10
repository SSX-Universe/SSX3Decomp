#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016F068", limitPoint__14cCTBoundObjBoxR8t4Vector);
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
