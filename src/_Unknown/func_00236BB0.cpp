#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "fe/ovstates.h"
#include "network/gamecomm.h"
#include "visualfx/cutscenetransitionman.h"

INCLUDE_ASM("_Unknown/func_00236BB0", gainFocus__16cGFPreEventStatei);
#ifdef SKIP_ASM
void cGFPreEventState::gainFocus(int startupFlag)
{
    mOverlayDone = false;
    if (cGameComm::instance && cGameComm::instance->mError) {
        SSXApp->getGame()->getCutSceneTransitionman()->ForceToRegularMode();
        cBE::setState(0);
        return;
    }
    cOVStateManager::gotoOverlay(kGFSM_PreEvent);
    cPauseState::push(kPauseState_EventOverlay);
    SSXApp->getGame()->getCutSceneTransitionman()->ForceToRegularMode();
    cBE::setState(0);
}
#endif
