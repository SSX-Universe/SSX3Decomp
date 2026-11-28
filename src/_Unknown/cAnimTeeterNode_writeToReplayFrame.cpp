#include "common.h"
#include "object/animteeter.h"
#include "bx/replayframe.h"

INCLUDE_ASM("_Unknown/cAnimTeeterNode_writeToReplayFrame", writeToReplayFrame__15cAnimTeeterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the cAnimNode part, then its own teeter state.
void cAnimTeeterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimTeeterNodeState*>(this)), sizeof(cAnimTeeterNodeState));
}
#endif
