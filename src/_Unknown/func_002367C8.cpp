#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_002367C8", readFromReplayFrame__18cGFUserSelectStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFUserSelectState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mCurrState), sizeof(mCurrState));
    frame->read(reinterpret_cast<char*>(&mMode), sizeof(mMode));
    frame->read(reinterpret_cast<char*>(&mOverlayDone), sizeof(mOverlayDone));
    frame->read(reinterpret_cast<char*>(&mNextLocation), sizeof(mNextLocation));
}
#endif
