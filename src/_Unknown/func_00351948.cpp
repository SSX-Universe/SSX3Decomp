#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_00351948", transform__14cMeshAnimFrameRC8t4Matrix);
#ifdef SKIP_ASM
// Applies a matrix to the frame's (PSP name).
void cMeshAnimFrame::transform(const t4Matrix& matrix)
{
    FrameMatrix = FrameMatrix * matrix;
}
#endif
