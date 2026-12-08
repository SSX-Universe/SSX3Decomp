#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "keyframeanim.h"
#endif
#include "object/keyframeanim.h"

// Out-of-line copies of the inlines in object/keyframeanim.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cMeshAnimFrame", __14cMeshAnimFrame);
#ifdef SKIP_ASM
// Inline in keyframeanim.h; emitted here by the #pragma implementation.
#endif

INCLUDE_ASM("_Unknown/cMeshAnimFrame", _$_14cMeshAnimFrame);
#ifdef SKIP_ASM
cMeshAnimFrame::~cMeshAnimFrame()
{
}
#endif

INCLUDE_ASM("_Unknown/cMeshAnimFrame", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
void cMeshAnimFrame::init()
{
    FrameMatrix = t4Matrix::Identity;
}
#endif

INCLUDE_ASM("_Unknown/cMeshAnimFrame", getFrameMatrix__C14cMeshAnimFrame);
