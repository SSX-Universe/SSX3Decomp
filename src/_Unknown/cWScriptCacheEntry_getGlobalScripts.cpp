#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getGlobalScripts", getGlobalScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
// The global scripts, once the scripts are resolved (state 3).
const tWScriptGlobalData* cWScriptCacheEntry::getGlobalScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->Unknown14;
    }
    return 0;
}
#endif
