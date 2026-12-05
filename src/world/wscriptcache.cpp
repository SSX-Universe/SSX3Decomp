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

INCLUDE_ASM("world/wscriptcache", update__13cWScriptCache);
#ifdef SKIP_ASM
void cWScriptCache::update()
{
    for (unsigned int i = 0; i < mNumSections; i++) {
        mpCache[i].update();
    }
}
#endif

INCLUDE_ASM("world/wscriptcache", load__13cWScriptCacheUiRC9cBXString);
#ifdef SKIP_ASM
void cWScriptCache::load(unsigned int section, const cBXString& name)
{
    mpCache[section].load(name);
}
#endif

INCLUDE_ASM("world/wscriptcache", load__13cWScriptCacheUiP17tScriptFileHeader);
#ifdef SKIP_ASM
void cWScriptCache::load(unsigned int section, tScriptFileHeader* header)
{
    mpCache[section].load(section, header);
}
#endif

INCLUDE_ASM("world/wscriptcache", getScriptBase__C13cWScriptCacheUi);
#ifdef SKIP_ASM
const tScriptFileHeader* cWScriptCache::getScriptBase(unsigned int section) const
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

INCLUDE_ASM("world/wscriptcache", _$_18cWScriptCacheEntry);

INCLUDE_ASM("world/wscriptcache", update__18cWScriptCacheEntry);

INCLUDE_ASM("world/wscriptcache", load__18cWScriptCacheEntryRC9cBXString);

INCLUDE_ASM("world/wscriptcache", load__18cWScriptCacheEntryUiP17tScriptFileHeader);

INCLUDE_ASM("world/wscriptcache", unload__18cWScriptCacheEntry);

INCLUDE_ASM("world/wscriptcache", resolve__18cWScriptCacheEntryP6cWorldUi);

INCLUDE_ASM("world/wscriptcache", getWScriptHeaderId__C18cWScriptCacheEntryPC15tInstanceRecordi);

