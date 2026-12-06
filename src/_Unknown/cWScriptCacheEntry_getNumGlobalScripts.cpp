#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getNumGlobalScripts", getNumGlobalScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumGlobalScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumGlobalScriptData;
    }
    return 0;
}
#endif
