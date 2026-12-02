#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ai/ai.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00236F40", update__14cGFPodiumState);
#ifdef SKIP_ASM
// Moves on once the main NIS list has stopped (or is in state 5).
void cGFPodiumState::update()
{
    int state = ScriptEngine->GetNISListPlayState(keNISList_Main);
    bool playing = state != 0 && state != 5;
    if (!playing) {
        gotoNextState();
    }
}
#endif
