#include "common.h"
#include "object/animdelta.h"
#include "bx/replayframe.h"

INCLUDE_ASM("_Unknown/func_00359270", __14cAnimDeltaNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int id, cBxReplayFrame* data) : cAnimObjectNode(id, data)
{
    data->read(reinterpret_cast<char*>(&Delta), sizeof(Delta));
}
#endif
