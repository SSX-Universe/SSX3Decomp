#include "common.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("world/wscriptcache", init__13cWScriptCachei);

INCLUDE_ASM("world/wscriptcache", _$_13cWScriptCache);
#ifdef SKIP_ASM
cWScriptCache::~cWScriptCache()
{
    if (mpCache)
    {
        delete[] mpCache;
    }
    mpWScriptCache = 0;
}
#endif

INCLUDE_ASM("world/wscriptcache", func_003AC980);

INCLUDE_ASM("world/wscriptcache", func_003AC9E0);

INCLUDE_ASM("world/wscriptcache", func_003ACA10);

INCLUDE_ASM("world/wscriptcache", getScriptBase__C13cWScriptCacheUi);
#ifdef SKIP_ASM
const tWScriptHeader* cWScriptCache::getScriptBase(unsigned int section) const
{
    return mpCache[section].getScriptHeader();
}
#endif

INCLUDE_ASM("world/wscriptcache", __18cWScriptCacheEntry);
#ifdef SKIP_ASM
cWScriptCacheEntry::cWScriptCacheEntry()
{
    mState = 0;
    mpScriptHeader = 0;
    mAsyncHandle = -1;
    mStreamed = 0;
}
#endif

