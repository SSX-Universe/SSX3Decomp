#include "common.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_00236198", update__23cGFSessionTeleportState);
#ifdef SKIP_ASM
void cGFSessionTeleportState::update()
{
    SSXApp->getGame()->setState(1, 0, false);
}
#endif
