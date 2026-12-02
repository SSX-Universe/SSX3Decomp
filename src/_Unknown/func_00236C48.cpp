#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ai/ai.h"
#include "network/gamecomm.h"

INCLUDE_ASM("_Unknown/func_00236C48", update__16cGFPreEventState);
#ifdef SKIP_ASM
// Moves on once the overlay is done, unless the network game has an error.
void cGFPreEventState::update()
{
    if (cGameComm::instance == 0 || !cGameComm::instance->mError) {
        if (mOverlayDone == true) {
            gotoNextState();
        }
    }
}
#endif
