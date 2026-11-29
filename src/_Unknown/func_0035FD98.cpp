#include "common.h"
#include "bx/replayframe.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/func_0035FD98", writeToReplayFrame__17cUVScrollModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(this), sizeof(cUVScrollModifier));
}
#endif
