#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_00236B38", loseFocus__21cGFTransportWaitState);
#ifdef SKIP_ASM
void cGFTransportWaitState::loseFocus()
{
    mpGame->getAI()->restart(AIS_PreRace);
}
#endif
