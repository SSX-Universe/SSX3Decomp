#include "common.h"
#include "object/keyframeanim.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00351800", update__14cMeshAnimFramef);
#ifdef SKIP_ASM
void cMeshAnimFrame::update(float time)
{
    cAnimFrame::update(time);
    t3Vector rot(deg2rad(-Vals[3]), deg2rad(-Vals[4]), deg2rad(-Vals[5]));
    FrameMatrix.makeAnimMat(*reinterpret_cast<const t3Vector*>(Vals), rot);
}
#endif
