#include "common.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_003AD198", getOcclusionMan__Fv);
#ifdef SKIP_ASM
// Returns the game's occlusion manager.
cOcclusionMan* getOcclusionMan()
{
    return SSXApp->Game->OcclusionMan;
}
#endif
