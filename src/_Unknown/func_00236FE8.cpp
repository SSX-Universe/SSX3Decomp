#include "common.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/bxloadindicator.h"
#include "wscript/wscriptman.h"
#include "fe/ovstates.h"

INCLUDE_ASM("_Unknown/func_00236FE8", gainFocus__19cGFReplayStartStatei);
#ifdef SKIP_ASM
// The replay starts with the missions and global scripts set up again, then shows the replay overlay (17).
void cGFReplayStartState::gainFocus(int startupFlag)
{
    cWScriptMan::TheWScriptMan->initMissions();
    cWScriptMan::TheWScriptMan->runGlobalScripts();
    SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_Section);
    cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(17));
}
#endif
