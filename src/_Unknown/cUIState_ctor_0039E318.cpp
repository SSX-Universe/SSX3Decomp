#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cUIState_ctor_0039E318", __8cUIStateP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cUIState::cUIState(cUIEngine* engine, cUIState* parentState)
    : mHashName(0), mpEngine(engine), mCurrentCtrl(-1), mCtrlBits(0xF), mpParentState(parentState)
{
    mpScreen = 0;
    mUserNum = -1;
}
#endif
