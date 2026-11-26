#include "common.h"
#include "object/animnode.h"
#include "bx/replayframe.h"

INCLUDE_ASM("object/animnode", cacheFrame__9cAnimNode);

INCLUDE_ASM("object/animnode", writeToReplayFrame__9cAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cMoveNode::writeToReplayFrame(data);
    data->write(static_cast<cAnimNodeState*>(this), sizeof(cAnimNodeState));
    // The PSP build writes a hashed section tag here; the PS2 build writes the word without setting it.
    int tag;
    data->write(&tag, sizeof(tag));
}
#endif

INCLUDE_ASM("object/animnode", setAnimMeshCache__9cAnimNode);

INCLUDE_RODATA("object/animnode", D_0048E860);

INCLUDE_RODATA("object/animnode", D_0048E870);

