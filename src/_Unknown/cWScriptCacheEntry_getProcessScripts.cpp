#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getProcessScripts", getProcessScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
// The process scripts, once the scripts are resolved (state 3).
const tWScriptProcessData* cWScriptCacheEntry::getProcessScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->Unknown2C;
    }
    return 0;
}
#endif
