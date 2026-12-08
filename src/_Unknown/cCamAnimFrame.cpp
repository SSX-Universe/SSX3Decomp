#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "keyframeanim.h"
#endif
#include "object/keyframeanim.h"

// Out-of-line copies of the inlines in object/keyframeanim.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cCamAnimFrame", __13cCamAnimFrame);
#ifdef SKIP_ASM
cCamAnimFrame::cCamAnimFrame() {}
#endif

INCLUDE_ASM("_Unknown/cCamAnimFrame", _$_13cCamAnimFrame);

INCLUDE_ASM("_Unknown/cCamAnimFrame", setAnimRecord__13cCamAnimFrameP11tAnimRecordf);

INCLUDE_ASM("_Unknown/cCamAnimFrame", getPosition__C13cCamAnimFrameR8t4Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getPosition(t4Vector& position) const
{
    position = t4Vector(Vals[0], Vals[1], Vals[2], 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/cCamAnimFrame", getAngles__C13cCamAnimFrameR8t3Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getAngles(t3Vector& angles) const
{
    angles = t3Vector(Vals[3], Vals[4], Vals[5]);
}
#endif

INCLUDE_ASM("_Unknown/cCamAnimFrame", getFocalLength__C13cCamAnimFrameRf);
#ifdef SKIP_ASM
void cCamAnimFrame::getFocalLength(float& focalLength) const
{
    focalLength = Vals[11];
}
#endif
