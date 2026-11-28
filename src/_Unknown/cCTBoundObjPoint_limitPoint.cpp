#include "common.h"
#include "camera/trigger/cameratriggeractions.h"

INCLUDE_ASM("_Unknown/cCTBoundObjPoint_limitPoint", limitPoint__16cCTBoundObjPointR8t4Vector);
#ifdef SKIP_ASM
void cCTBoundObjPoint::limitPoint(t4Vector& point)
{
    point = t4Vector(Pos.x, Pos.y, Pos.z, 1.0f);
}
#endif
