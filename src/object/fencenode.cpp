#include "common.h"
#include "object/fencenode.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/fencenode", func_0034C8E8);

INCLUDE_ASM("object/fencenode", func_0034CAB8);

INCLUDE_ASM("object/fencenode", _$_10cFenceNode);

INCLUDE_ASM("object/fencenode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cFenceNodeState*>(this)), sizeof(cFenceNodeState));
    setupFence();
}
#endif

INCLUDE_ASM("object/fencenode", func_0034CC80);

INCLUDE_ASM("object/fencenode", func_0034CDE8);

INCLUDE_ASM("object/fencenode", update__10cFenceNode);

INCLUDE_ASM("object/fencenode", func_0034CF98);

INCLUDE_ASM("object/fencenode", setupFence__10cFenceNode);


INCLUDE_ASM("object/fencenode", onCollide__10cFenceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);

INCLUDE_ASM("object/fencenode", func_0034D6F0);

INCLUDE_ASM("object/fencenode", render__10cFenceNode);

INCLUDE_ASM("object/fencenode", writeToReplayFrame__10cFenceNodeP14cBxReplayFrame);

