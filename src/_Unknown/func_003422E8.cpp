#include "common.h"
#include "object/animteeter.h"
#include "bx/replayframe.h"

INCLUDE_ASM("_Unknown/func_003422E8", __15cAnimTeeterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimTeeterNode::cAnimTeeterNode(const int id, cBxReplayFrame* data) : cAnimNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimTeeterNodeState*>(this)), sizeof(cAnimTeeterNodeState));
    setRootTransformDirty();
}
#endif
