#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_00351480", __14cMeshAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cMeshAnimFrame::cMeshAnimFrame(const tAnimRecord* record, float time) : cAnimFrame(record, time)
{
    FrameMatrix = t4Matrix::Identity;
    AnimRecord = record;
    update(time);
}
#endif
