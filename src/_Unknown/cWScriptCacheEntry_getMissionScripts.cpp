#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getMissionScripts", getMissionScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
// The mission scripts, once the scripts are resolved (state 3).
const tWScriptMissionData* cWScriptCacheEntry::getMissionScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->Unknown24;
    }
    return 0;
}
#endif
