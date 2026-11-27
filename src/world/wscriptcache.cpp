#include "common.h"
#include "world/wscriptcache.h"
#include "bx/memman.h"

INCLUDE_ASM("world/wscriptcache", __13cWScriptCacheP6cWorld);
#ifdef SKIP_ASM
cWScriptCache::cWScriptCache(cWorld* world)
{
    mpWorld = world;
    mpCache = 0;
    init(1);
}
#endif

INCLUDE_ASM("world/wscriptcache", init__13cWScriptCachei);
#ifdef SKIP_ASM
void cWScriptCache::init(int numSections)
{
    if (mpCache) {
        delete[] mpCache;
    }
    mNumSections = numSections;
    cWScriptCacheEntry*& cache = mpCache; // retail takes the member's address before the allocation
    cache = new ("tWScriptCache", 0x20000000, 0) cWScriptCacheEntry[numSections];
    mNumLoading = 0;
}
#endif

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

