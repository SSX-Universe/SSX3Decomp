#include "common.h"
#include "main/bxloadindicator.h"
#include "main/game.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00235F20", loseFocus__16cGFNextHeatState);
#ifdef SKIP_ASM
void cGFNextHeatState::loseFocus()
{
    SSXApp->Game->LoadIndicator->Hide(cBXLoadIndicator::keLoadIndicator_NextHeat);
}
#endif
