#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/cCamAnimFrame_getPosition", getPosition__C13cCamAnimFrameR8t4Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getPosition(t4Vector& position) const
{
    position = t4Vector(Vals[0], Vals[1], Vals[2], 1.0f);
}
#endif
