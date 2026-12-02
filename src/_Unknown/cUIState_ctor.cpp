#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cUIState_ctor", __8cUIStateP9cUIEngine);
#ifdef SKIP_ASM
cUIState::cUIState(cUIEngine* engine)
    : mHashName(0), mpEngine(engine), mCurrentCtrl(-1), mCtrlBits(0xF), mpParentState(0)
{
    mpScreen = 0;
    mUserNum = -1;
}
#endif
