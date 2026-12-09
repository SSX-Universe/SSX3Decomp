#include "common.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_003AD188", func_003AD188__Fv);
#ifdef SKIP_ASM
// Returns the game object (SSXApp->Game).
cGame* func_003AD188()
{
    return SSXApp->Game;
}
#endif
