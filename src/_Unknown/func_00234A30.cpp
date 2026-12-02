#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00234A30", readFromReplayFrame__18cGFEventStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEventStartState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mPurgeCPURiders), sizeof(mPurgeCPURiders));
    frame->read(reinterpret_cast<char*>(&mHasTransitionNIS), sizeof(mHasTransitionNIS));
    frame->read(reinterpret_cast<char*>(&mSubState), sizeof(mSubState));
    frame->read(reinterpret_cast<char*>(&mOverlayDone), sizeof(mOverlayDone));
}
#endif
