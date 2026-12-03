#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_00351330", __10cAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
// Starts on record at time.
cAnimFrame::cAnimFrame(const tAnimRecord* record, float time)
{
    init();
    setAnimRecord(record);
    update(time);
}
#endif
