#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_00233B60", gainFocus__11cGFEndStatei);
#ifdef SKIP_ASM
void cGFEndState::gainFocus(int startupFlag)
{
    mpGame->setState(10, 0, false);
}
#endif
