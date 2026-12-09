#include "common.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_003AD198", func_003AD198__Fv);
#ifdef SKIP_ASM
// Returns the game's occlusion manager.
cOcclusionMan* func_003AD198()
{
    return SSXApp->Game->OcclusionMan;
}
#endif
