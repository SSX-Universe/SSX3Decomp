#include "common.h"
#include "object/counternode.h"
#include "wscript/wscriptargs.h"

INCLUDE_ASM("object/counternode", __12cCounterNodeiP15tInstanceRecordP16tMakeCounterData);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int id, tInstanceRecord* instance, tMakeCounterData* data)
    : cInstanceNode(id, ATYPE_COUNTER, instance)
{
    // Retail reads only the low half of the start count.
    Count = static_cast<short>(data->StartCount);
    Counted = 0;
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", update__12cCounterNode);

INCLUDE_ASM("object/counternode", signal__12cCounterNodeif);

INCLUDE_ASM("object/counternode", writeToReplayFrame__12cCounterNodeP14cBxReplayFrame);

