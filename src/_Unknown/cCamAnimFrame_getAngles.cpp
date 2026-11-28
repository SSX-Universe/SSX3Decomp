#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/cCamAnimFrame_getAngles", getAngles__C13cCamAnimFrameR8t3Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getAngles(t3Vector& angles) const
{
    angles = t3Vector(Vals[3], Vals[4], Vals[5]);
}
#endif
