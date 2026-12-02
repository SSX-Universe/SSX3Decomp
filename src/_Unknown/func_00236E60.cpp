#include "common.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_00236E60", update__17cGFPostEventState);
#ifdef SKIP_ASM
// Once the post-event overlay is done, on to the next heat (state 14).
void cGFPostEventState::update()
{
    if (mOverlayDone == true) {
        SSXApp->getGame()->setState(14, 2, false);
    }
}
#endif
