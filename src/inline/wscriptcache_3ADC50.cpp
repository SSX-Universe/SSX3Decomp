// Out-of-line copies of the inlines in wscriptcache.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/chunkresolve_3ADC18.
#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("inline/wscriptcache_3ADC50", getWScriptScript__C18cWScriptCacheEntryUi);
#ifdef SKIP_ASM
// The script at index in the script table, once the data is resolved (the PSP asserts on the header and the index).
const char* cWScriptCacheEntry::getWScriptScript(unsigned int scriptIndex) const
{
    if (mState == 3) {
        return mpScriptHeader->WScriptScriptHeaders[scriptIndex];
    }
    return 0;
}
#endif

INCLUDE_ASM("inline/wscriptcache_3ADC50", getNumGlobalScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumGlobalScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumGlobalScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("inline/wscriptcache_3ADC50", getGlobalScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
// The global scripts, once the scripts are resolved (state 3).
const tWScriptGlobalData* cWScriptCacheEntry::getGlobalScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->GlobalScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("inline/wscriptcache_3ADC50", getNumProcessScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumProcessScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumProcessScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("inline/wscriptcache_3ADC50", getProcessScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
// The process scripts, once the scripts are resolved (state 3).
const tWScriptProcessData* cWScriptCacheEntry::getProcessScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->ProcessScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("inline/wscriptcache_3ADC50", getNumMissionScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
int cWScriptCacheEntry::getNumMissionScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->NumMissionScriptData;
    }
    return 0;
}
#endif

INCLUDE_ASM("inline/wscriptcache_3ADC50", getMissionScripts__C18cWScriptCacheEntry);
#ifdef SKIP_ASM
// The mission scripts, once the scripts are resolved (state 3).
const tWScriptMissionData* cWScriptCacheEntry::getMissionScripts() const
{
    if (mState == 3 && mpScriptHeader != 0) {
        return mpScriptHeader->MissionScriptData;
    }
    return 0;
}
#endif
