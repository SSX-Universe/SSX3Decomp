#include "common.h"
#include "object/physicsmodifier.h"
#include "bx/replayframe.h"

INCLUDE_ASM("object/physicsmodifier", __16cPhysicsModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cPhysicsModifier::cPhysicsModifier(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(&Active), sizeof(Active));
}
#endif

#include "object/physicsmodifier.h"
#include "bx/replayframe.h"

INCLUDE_ASM("object/physicsmodifier", writeToReplayFrame__16cPhysicsModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPhysicsModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(&Active), sizeof(Active));
}
#endif
