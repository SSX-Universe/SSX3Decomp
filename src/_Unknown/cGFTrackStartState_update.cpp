#include "common.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/sectionman.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/cGFTrackStartState_update", update__18cGFTrackStartState);
#ifdef SKIP_ASM
// Triggers the sky swap once the transport sequence is over, and moves on when the second NIS list stops.
void cGFTrackStartState::update()
{
    if (mCheckTransportEnd && !ScriptEngine->IsInTransportSequence()) {
        SSXApp->getGame()->getSectionMan()->tiggerskyswap();
        mCheckTransportEnd = false;
    }
    if (!ScriptEngine->GetNISListPlayState(keNISList_AuxTransition)) {
        gotoNextState();
    }
}
#endif
