#include "common.h"
#include "object/physicsmodifier.h"
#include "bx/replayframe.h"

INCLUDE_ASM("_Unknown/func_003584B8", writeToReplayFrame__16cPhysicsModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPhysicsModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(&Active), sizeof(Active));
}
#endif
