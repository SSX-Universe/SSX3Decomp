// Out-of-line copies of the inlines in keyframeanim.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/keyframeanim_3611A0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "keyframeanim.h"
#endif
#include "object/keyframeanim.h"
// Out-of-line copies of the inlines in object/keyframeanim.h (#pragma implementation).

INCLUDE_ASM("inline/keyframeanim_361248", __14cMeshAnimFrame);
#ifdef SKIP_ASM
// Inline in keyframeanim.h; emitted here by the #pragma implementation.
#endif

INCLUDE_ASM("inline/keyframeanim_361248", _$_14cMeshAnimFrame);
#ifdef SKIP_ASM
cMeshAnimFrame::~cMeshAnimFrame()
{
}
#endif

INCLUDE_ASM("inline/keyframeanim_361248", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
void cMeshAnimFrame::init()
{
    FrameMatrix = t4Matrix::Identity;
}
#endif

INCLUDE_ASM("inline/keyframeanim_361248", getFrameMatrix__C14cMeshAnimFrame);

INCLUDE_ASM("inline/keyframeanim_361248", __13cCamAnimFrame);
#ifdef SKIP_ASM
cCamAnimFrame::cCamAnimFrame() {}
#endif

INCLUDE_ASM("inline/keyframeanim_361248", _$_13cCamAnimFrame);

INCLUDE_ASM("inline/keyframeanim_361248", setAnimRecord__13cCamAnimFrameP11tAnimRecordf);

INCLUDE_ASM("inline/keyframeanim_361248", getPosition__C13cCamAnimFrameR8t4Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getPosition(t4Vector& position) const
{
    position = t4Vector(Vals[0], Vals[1], Vals[2], 1.0f);
}
#endif

INCLUDE_ASM("inline/keyframeanim_361248", getAngles__C13cCamAnimFrameR8t3Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getAngles(t3Vector& angles) const
{
    angles = t3Vector(Vals[3], Vals[4], Vals[5]);
}
#endif

INCLUDE_ASM("inline/keyframeanim_361248", getFocalLength__C13cCamAnimFrameRf);
#ifdef SKIP_ASM
void cCamAnimFrame::getFocalLength(float& focalLength) const
{
    focalLength = Vals[11];
}
#endif
