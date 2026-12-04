#include "common.h"
#include "object/fencenode.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_0034CBE8", __10cFenceNodeiP14cBxReplayFrame);

#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cFenceNodeState*>(this)), sizeof(cFenceNodeState));
    setupFence();
}
#endif
