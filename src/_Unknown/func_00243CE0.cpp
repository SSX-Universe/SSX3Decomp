#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "gamestate.h"
#endif
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00243CE0", isPreloadComplete__10cGameState);
#ifdef SKIP_ASM
bool cGameState::isPreloadComplete()
{
    return true;
}
#endif
