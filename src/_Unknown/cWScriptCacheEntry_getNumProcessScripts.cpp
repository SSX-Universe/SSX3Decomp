#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getNumProcessScripts", getNumProcessScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumProcessScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumProcessScriptData;
    }
    return 0;
}
#endif
