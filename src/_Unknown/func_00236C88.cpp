#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_00236C88", loseFocus__16cGFPreEventState);
#ifdef SKIP_ASM
void cGFPreEventState::loseFocus()
{
    cPauseState::pop();
    ResetGameState();
}
#endif
