#include "common.h"
#include "realmem.h"
#include "refpack.h"
#include "asyncfile.h"
#include "world/wscriptcache.h"
#include "bx/memman.h"
#include "world/world.h"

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
#ifdef SKIP_ASM
cWScriptCacheEntry::~cWScriptCacheEntry()
{
    if (mpScriptHeader != 0 && mStreamed == 0) {
        delete[] mpScriptHeader;
    }
}
#endif

INCLUDE_ASM("world/wscriptcache", update__18cWScriptCacheEntry);
#ifdef SKIP_ASM
void cWScriptCacheEntry::update()
{
    if (mState == 1 && ASYNCFILE_getstatus(mAsyncHandle) == 1) {
        void* data = 0;
        int size = 0;
        ASYNCFILE_release(mAsyncHandle, &data, &size);
        if (data != 0 && size > 0) {
            int unpackedSize = unpacksizez(data);
            if (unpackedSize > 0) {
                mpScriptHeader =
                    reinterpret_cast<tScriptFileHeader*>(new ("WScriptFile", 0x20000000, 0) char[unpackedSize]);
                unpack(data, mpScriptHeader);
            } else {
                mpScriptHeader = reinterpret_cast<tScriptFileHeader*>(new ("WScriptFile", 0x20000000, 0) char[size]);
                MEM_copy(mpScriptHeader, data, size);
            }
            MEM_free(data);
        }
        mState = 2;
    }
}
#endif

INCLUDE_ASM("world/wscriptcache", load__18cWScriptCacheEntryRC9cBXString);
#ifdef SKIP_ASM
void cWScriptCacheEntry::load(const cBXString& name)
{
    mStreamed = 0;
    mAsyncHandle = ASYNCFILE_load("|" + name + ".ssf", 0x100);
    if (mAsyncHandle > 0) {
        mState = 1;
    } else {
        mState = 2;
    }
}
#endif

INCLUDE_ASM("world/wscriptcache", load__18cWScriptCacheEntryUiP17tScriptFileHeader);
#ifdef SKIP_ASM
void cWScriptCacheEntry::load(unsigned int section, tScriptFileHeader* header)
{
    mpScriptHeader = header;
    mStreamed = 1;
    mState = 2;
    resolve(cWorld::getTheWorld(), section);
}
#endif

INCLUDE_ASM("world/wscriptcache", unload__18cWScriptCacheEntry);
#ifdef SKIP_ASM
// Frees the script data unless it was streamed with its section, which owns it then.
void cWScriptCacheEntry::unload()
{
    if (mpScriptHeader != 0) {
        if (mStreamed == 0) {
            delete[] mpScriptHeader;
        }
        mpScriptHeader = 0;
    }
    mState = 0;
}
#endif

INCLUDE_ASM("world/wscriptcache", resolve__18cWScriptCacheEntryP6cWorldUi);

INCLUDE_ASM("world/wscriptcache", getWScriptHeaderId__C18cWScriptCacheEntryPC15tInstanceRecordi);
#ifdef SKIP_ASM
// 84.42%: same behaviour; retail keeps a second copy of the invalid return. See docs/problematic_functions.md.
// The id of script number index of the instance's script header, or the invalid id.
tResourceID cWScriptCacheEntry::getWScriptHeaderId(const tInstanceRecord* instance, int index) const
{
    if (instance->m_pCollideRecord == 0 || mpScriptHeader == 0) {
        return tResourceID::Invalid();
    }
    tResourceID id = instance->m_pCollideRecord->InstanceScriptId;
    if (id != tResourceID::Invalid()) {
        return mpScriptHeader->Unknown1C[id.m_ID >> 8].Ids[index];
    }
    return tResourceID::Invalid();
}
#endif

