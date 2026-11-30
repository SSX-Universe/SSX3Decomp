#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/cGameState_gotoNextState", gotoNextState__10cGameState);
#ifdef SKIP_ASM

void cGameState::gotoNextState()
{
    if (mNextState != 0) {
        mpGame->setState(mNextState, mStartupFlag, false);
    }
}
#endif
