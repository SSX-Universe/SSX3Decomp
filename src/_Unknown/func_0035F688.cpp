#include "common.h"
#include "bx/replayframe.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/func_0035F688", writeToReplayFrame__16cTexFlipModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTexFlipModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cTexFlipModifierState*>(this)),
                 sizeof(cTexFlipModifierState));
    frame->writeReplayInstance(Instance);
}
#endif
