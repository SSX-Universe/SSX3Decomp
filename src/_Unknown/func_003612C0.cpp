#ifdef SKIP_ASM
#pragma implementation "keyframeanim.h"
#endif

#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_003612C0", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
void cMeshAnimFrame::init()
{
    FrameMatrix = t4Matrix::Identity;
}
#endif
