#ifdef SKIP_ASM
#pragma implementation "keyframeanim.h"
#endif

#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("object/keyframeanim", __10cAnimFrame);
#ifdef SKIP_ASM
// Inline in keyframeanim.h; emitted here by the #pragma implementation.
#endif

INCLUDE_ASM("object/keyframeanim", _$_10cAnimFrame);
#ifdef SKIP_ASM
// Inline in keyframeanim.h; emitted here by the #pragma implementation.
#endif

INCLUDE_ASM("object/keyframeanim", getAngles__C10cAnimFrameR8t4Vector);
#ifdef SKIP_ASM
// The animated angles are channels 3-5, negated.
void cAnimFrame::getAngles(t4Vector& angles) const
{
    t4Vector result;
    result.x = -Vals[3];
    result.y = -Vals[4];
    result.z = -Vals[5];
    result.w = 0.0f;
    angles = result;
}
#endif

INCLUDE_ASM("object/keyframeanim", __14cMeshAnimFrame);
#ifdef SKIP_ASM
// Inline in keyframeanim.h; emitted here by the #pragma implementation.
#endif

INCLUDE_ASM("object/keyframeanim", _$_14cMeshAnimFrame);
#ifdef SKIP_ASM
cMeshAnimFrame::~cMeshAnimFrame()
{
}
#endif

INCLUDE_ASM("object/keyframeanim", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
void cMeshAnimFrame::init()
{
    FrameMatrix = t4Matrix::Identity;
}
#endif

