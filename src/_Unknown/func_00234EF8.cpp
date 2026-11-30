#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00234EF8", __18cGFTrackStartState);
#ifdef SKIP_ASM
cGFTrackStartState::cGFTrackStartState()
{
    mNextState = 4;
    mPreLoadState = 5;
    mPlayFirstTimeBCVideo = false;
    mPreLoadTicks = 0;
    mCheckTransportEnd = false;
}
#endif
