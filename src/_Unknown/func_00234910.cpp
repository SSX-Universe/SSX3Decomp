#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00234910", ReadyEvent__18cGFEventStartState);
#ifdef SKIP_ASM
// Starts the transition NIS list if the script engine is waiting on it, then the main one.
void cGFEventStartState::ReadyEvent()
{
    bool waiting = ScriptEngine->mPlayingNISList == keNISList_Num;
    if (waiting) {
        ScriptEngine->PlayNISList(keNISList_AuxTransition, true, true);
    }
    waiting = ScriptEngine->mPlayingNISList == keNISList_Num;
    if (waiting) {
        ScriptEngine->PlayNISList(keNISList_Main, true, true);
    }
    mHasTransitionNIS = false;
    if (ScriptEngine->mPlayingNISList == keNISList_AuxTransition) {
        mHasTransitionNIS = true;
    }
}
#endif
