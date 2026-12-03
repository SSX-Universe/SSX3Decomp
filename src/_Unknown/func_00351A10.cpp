#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_00351A10", __13cCamAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cCamAnimFrame::cCamAnimFrame(const tAnimRecord* record, float time) : cAnimFrame(record, time)
{
    update(time);
}
#endif
