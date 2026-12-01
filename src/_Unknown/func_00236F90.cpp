#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_00236F90", loseFocus__14cGFPodiumState);
#ifdef SKIP_ASM
void cGFPodiumState::loseFocus()
{
    SSXApp->getGame()->getAI()->ComputerActorsActive = false;
}
#endif
