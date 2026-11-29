#include "common.h"
#include "bx/replayframe.h"
#include "object/animdelta.h"

INCLUDE_ASM("_Unknown/func_00359410", writeToReplayFrame__14cAnimDeltaNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Delta), sizeof(Delta));
}
#endif
