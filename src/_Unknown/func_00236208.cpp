#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236208", __18cGFUserSelectState);
#ifdef SKIP_ASM
cGFUserSelectState::cGFUserSelectState()
{
    mNextState = 4;
    mNextLocation = 23;
    mOverlayDone = false;
    mMode = 0;
}
#endif
