#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00233B28", readFromReplayFrame__10cGameStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameState::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&mNextState), sizeof(mNextState));
}
#endif
