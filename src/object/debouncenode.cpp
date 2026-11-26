#include "common.h"
#include "object/debouncenode.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/debouncenode", __13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceDataP13cInstanceNode);

INCLUDE_ASM("object/debouncenode", __13cDebounceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int id, cBxReplayFrame* data) : cMoveNode(id, data)
{
    data->read(reinterpret_cast<char*>(&Life), 4);
    data->read(reinterpret_cast<char*>(&Type), 4);
}
#endif

