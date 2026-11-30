#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00235A18", readFromReplayFrame__18cGFTrackStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTrackStartState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mPreLoadState), sizeof(mPreLoadState));
    frame->read(reinterpret_cast<char*>(&mPlayFirstTimeBCVideo), sizeof(mPlayFirstTimeBCVideo));
    frame->read(reinterpret_cast<char*>(&mPreLoadTicks), sizeof(mPreLoadTicks));
}
#endif
