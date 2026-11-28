#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/cGFTrackStartState_isPreloadComplete", isPreloadComplete__18cGFTrackStartState);
#ifdef SKIP_ASM
bool cGFTrackStartState::isPreloadComplete()
{
    return mPreLoadState == 5;
}
#endif
