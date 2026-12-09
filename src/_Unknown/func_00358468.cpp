#include "common.h"
#include "object/physicsmodifier.h"
#include "bx/replayframe.h"

INCLUDE_ASM("_Unknown/func_00358468", __16cPhysicsModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cPhysicsModifier::cPhysicsModifier(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(&Active), sizeof(Active));
}
#endif
