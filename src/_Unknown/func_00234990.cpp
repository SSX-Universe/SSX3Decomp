#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00234990", writeToReplayFrame__18cGFEventStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEventStartState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mPurgeCPURiders), sizeof(mPurgeCPURiders));
    frame->write(reinterpret_cast<const char*>(&mHasTransitionNIS), sizeof(mHasTransitionNIS));
    frame->write(reinterpret_cast<const char*>(&mSubState), sizeof(mSubState));
    frame->write(reinterpret_cast<const char*>(&mOverlayDone), sizeof(mOverlayDone));
}
#endif
