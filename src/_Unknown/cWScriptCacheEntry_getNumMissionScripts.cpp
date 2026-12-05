#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getNumMissionScripts", getNumMissionScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumMissionScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumMissionScriptData;
    }
    return 0;
}
#endif
