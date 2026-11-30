#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00235990", writeToReplayFrame__18cGFTrackStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTrackStartState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mPreLoadState), sizeof(mPreLoadState));
    frame->write(reinterpret_cast<const char*>(&mPlayFirstTimeBCVideo), sizeof(mPlayFirstTimeBCVideo));
    frame->write(reinterpret_cast<const char*>(&mPreLoadTicks), sizeof(mPreLoadTicks));
}
#endif
