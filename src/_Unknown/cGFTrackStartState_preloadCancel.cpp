#include "common.h"
#include "main/gamestate.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/cGFTrackStartState_preloadCancel", preloadCancel__18cGFTrackStartState);
#ifdef SKIP_ASM
void cGFTrackStartState::preloadCancel()
{
    ScriptEngine->PurgeTrack();
    ScriptEngine->ResetNISList(keNISList_AuxTransition);
    mPreLoadState = 5;
}
#endif
