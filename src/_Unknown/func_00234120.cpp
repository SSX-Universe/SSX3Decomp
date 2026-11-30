#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00234120", readFromReplayFrame__18cGFFinishlineStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFFinishlineState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mSubState), sizeof(mSubState));
    frame->read(reinterpret_cast<char*>(&mShowEventResultsDelay), sizeof(mShowEventResultsDelay));
}
#endif
