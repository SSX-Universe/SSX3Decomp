#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00234188", __18cGFEventStartState);
#ifdef SKIP_ASM
cGFEventStartState::cGFEventStartState()
{
    mNextState = 2;
    mSubState = 4;
    mPurgeCPURiders = false;
    mHasTransitionNIS = false;
    mOverlayDone = false;
}
#endif
