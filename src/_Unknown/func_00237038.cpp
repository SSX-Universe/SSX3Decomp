#include "common.h"
#include "main/gamestate.h"
#include "wscript/wscriptman.h"

INCLUDE_ASM("_Unknown/func_00237038", loseFocus__19cGFReplayStartState);
#ifdef SKIP_ASM
// Missions are rebuilt from scratch for the replay.
void cGFReplayStartState::loseFocus()
{
    cWScriptMan::TheWScriptMan->purgeMissions();
    cWScriptMan::TheWScriptMan->setupMissions();
}
#endif
