#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_00236EA0", loseFocus__17cGFPostEventState);
#ifdef SKIP_ASM
void cGFPostEventState::loseFocus()
{
    mpGame->getUI()->getStateStack()->purgeNormalStates();
}
#endif
