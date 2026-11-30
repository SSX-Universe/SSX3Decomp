#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_002340B8", writeToReplayFrame__18cGFFinishlineStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFFinishlineState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mSubState), sizeof(mSubState));
    frame->write(reinterpret_cast<const char*>(&mShowEventResultsDelay), sizeof(mShowEventResultsDelay));
}
#endif
