#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00233AF0", writeToReplayFrame__10cGameStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameState::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(&mNextState), sizeof(mNextState));
}
#endif
