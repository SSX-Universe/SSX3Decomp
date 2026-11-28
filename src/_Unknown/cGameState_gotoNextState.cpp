#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/cGameState_gotoNextState", gotoNextState__10cGameState);
#ifdef SKIP_ASM
// The game (a small-data pointer; see docs/unnamed_symbols.md).
extern cGame* D_004A2C68;

void cGameState::gotoNextState()
{
    if (mNextState != 0) {
        D_004A2C68->setState(mNextState, mStartupFlag, false);
    }
}
#endif
