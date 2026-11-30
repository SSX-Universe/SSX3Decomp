#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00236728", writeToReplayFrame__18cGFUserSelectStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFUserSelectState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mCurrState), sizeof(mCurrState));
    frame->write(reinterpret_cast<const char*>(&mMode), sizeof(mMode));
    frame->write(reinterpret_cast<const char*>(&mOverlayDone), sizeof(mOverlayDone));
    frame->write(reinterpret_cast<const char*>(&mNextLocation), sizeof(mNextLocation));
}
#endif
