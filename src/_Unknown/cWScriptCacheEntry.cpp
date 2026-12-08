#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getWScriptScript__C18cWScriptCacheEntryUi);
#ifdef SKIP_ASM
// The script at index in the script table, once the data is resolved (the PSP asserts on the header and the index).
const char* cWScriptCacheEntry::getWScriptScript(unsigned int index) const
{
    if (mState == 3) {
        return mpScriptHeader->Unknown3C[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getNumGlobalScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumGlobalScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumGlobalScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getGlobalScripts__C18cWScriptCacheEntry);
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

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getNumProcessScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumProcessScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumProcessScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getProcessScripts__C18cWScriptCacheEntry);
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

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getNumMissionScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumMissionScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumMissionScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cWScriptCacheEntry", getMissionScripts__C18cWScriptCacheEntry);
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
