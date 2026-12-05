#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("_Unknown/cWScriptCacheEntry_getWScriptScript", getWScriptScript__C18cWScriptCacheEntryUi);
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
