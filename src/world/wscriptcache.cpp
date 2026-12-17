#include "common.h"
#include "realmem.h"
#include "refpack.h"
#include "asyncfile.h"
#include "world/wscriptcache.h"
#include "bx/memman.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/spline3d.h"
#include "wscript/wscriptprocess.h"
#include "wscript/wscriptmission.h"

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
void cWScriptCache::load(unsigned int sectionId, const cBXString& fileName)
{
    mpCache[sectionId].load(fileName);
}
#endif

INCLUDE_ASM("world/wscriptcache", load__13cWScriptCacheUiP17tScriptFileHeader);
#ifdef SKIP_ASM
void cWScriptCache::load(unsigned int sectionId, tScriptFileHeader* pData)
{
    mpCache[sectionId].load(sectionId, pData);
}
#endif

INCLUDE_ASM("world/wscriptcache", getScriptBase__C13cWScriptCacheUi);
#ifdef SKIP_ASM
const tScriptFileHeader* cWScriptCache::getScriptBase(unsigned int sectionId) const
{
    return mpCache[sectionId].getScriptHeader();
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

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cWScriptCache* cWScriptCache::mpWScriptCache = 0;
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
void cWScriptCacheEntry::load(unsigned int sectionId, tScriptFileHeader* pData)
{
    mpScriptHeader = pData;
    mStreamed = 1;
    mState = 2;
    resolve(cWorld::getTheWorld(), sectionId);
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
#ifdef SKIP_ASM
// Turns an offset from base into a pointer, in place.
template <class T> inline void resolveOffset(T*& pointer, const void* base)
{
    pointer = reinterpret_cast<T*>(reinterpret_cast<int>(base) + reinterpret_cast<int>(pointer));
}

// Makes a loaded script file usable: drops it when its cookie or world checksum is wrong, turns its offsets into
// pointers, and hands the section's instances, collide records and splines their script settings (PSP name).
void cWScriptCacheEntry::resolve(cWorld* world, unsigned int sectionId)
{
    if (mpScriptHeader != 0 &&
        (*reinterpret_cast<const unsigned short*>(mpScriptHeader->Cookie) != 0x1000 ||
         mpScriptHeader->WorldCheckSum != world->getWorldCheckSum())) {
        if (mStreamed == 0) {
            delete[] mpScriptHeader;
        }
        mpScriptHeader = 0;
    }
    if (mpScriptHeader == 0) {
        mState = 3;
        return;
    }
    resolveOffset(mpScriptHeader->GlobalScriptData, mpScriptHeader);
    resolveOffset(mpScriptHeader->InstanceScriptData, mpScriptHeader);
    resolveOffset(mpScriptHeader->MissionScriptData, mpScriptHeader);
    resolveOffset(mpScriptHeader->ProcessScriptData, mpScriptHeader);
    resolveOffset(mpScriptHeader->TaskScriptData, mpScriptHeader);
    resolveOffset(mpScriptHeader->WScriptScriptHeaders, mpScriptHeader);
    resolveOffset(mpScriptHeader->CollideRecords, mpScriptHeader);
    resolveOffset(mpScriptHeader->CollideHandleTable, mpScriptHeader);
    resolveOffset(mpScriptHeader->CollideRecordEntryTable, mpScriptHeader);
    resolveOffset(mpScriptHeader->SplineData, mpScriptHeader);
    const char** block = mpScriptHeader->WScriptScriptHeaders;
    for (int i = 0; i < static_cast<int>(mpScriptHeader->NumWScriptScriptHeaders); i++, block++) {
        resolveOffset(*block, mpScriptHeader);
    }
    for (int i = 0; i < mpScriptHeader->NumCollideRecords; i++) {
        resolveOffset(mpScriptHeader->CollideRecordEntryTable[i], mpScriptHeader->CollideRecords);
    }
    tResourceID RID;
    RID.m_uiRID = 0xFFFFFFFF;
    RID.m_bfRID.m_uiSectionID = sectionId;
    for (int i = 0; i < mpScriptHeader->NumCollideHandleTable; i++) {
        RID.m_bfRID.m_uiUID = i;
        tInstanceRecord* inst = world->getInstanceResource(RID);
        const unsigned short* handle = &mpScriptHeader->CollideHandleTable[i]; // the PSP's tCollideRecordHandle* record
        tCollideRecord* record = mpScriptHeader->CollideRecordEntryTable[*handle];
        inst->m_pCollideRecord = record;
        int flags = record->InitFlags & 0xFFFF0000;
        inst->m_iFlags = flags | (flags >> 16) | 2;
    }
    for (int i = 0; i < mpScriptHeader->NumCollideRecords; i++) {
        tCollideRecord* record = mpScriptHeader->CollideRecordEntryTable[i];
        if (record->Method == 1 || record->Method == 3) {
            tResourceID id;
            id.m_uiRID = reinterpret_cast<unsigned int>(record->CollideModel);
            record->CollideModel = world->getCollideModelResource(id);
        } else {
            record->CollideModel = 0;
        }
    }
    int numsplines = mpScriptHeader->NumSplineData;
    for (int i = 0; i < numsplines; i++) {
        RID.m_bfRID.m_uiUID = i;
        tSplineRecord* spline = world->getSplineResource(RID);
        tWScriptSplineData tmp = mpScriptHeader->SplineData[i];
        spline->m_eSurfaceType = tmp.SurfaceType;
        spline->m_iFlags = tmp.Flags << 16;
        spline->m_iFlags = (spline->m_iFlags & 0xFFFF0000) | (static_cast<unsigned int>(spline->m_iFlags) >> 16);
    }
    int numProcessScripts = mpScriptHeader->NumProcessScriptData;
    tWScriptProcessData* process = const_cast<tWScriptProcessData*>(mpScriptHeader->ProcessScriptData);
    for (int i = 0; i < numProcessScripts; i++, process++) {
        resolveOffset(process->TaskData, mpScriptHeader);
    }
    int numMissionScripts = mpScriptHeader->NumMissionScriptData;
    tWScriptMissionData* mission = const_cast<tWScriptMissionData*>(mpScriptHeader->MissionScriptData);
    for (int i = 0; i < numMissionScripts; i++, mission++) {
        resolveOffset(mission->Unknown08, mpScriptHeader);
    }
    mState = 3;
}
#endif

INCLUDE_ASM("world/wscriptcache", getWScriptHeaderId__C18cWScriptCacheEntryPC15tInstanceRecordi);
#ifdef SKIP_ASM
// The id of script number index of the instance's script header, or the invalid id.
tResourceID cWScriptCacheEntry::getWScriptHeaderId(const tInstanceRecord* inst, int entry) const
{
    if (inst->m_pCollideRecord == 0 || mpScriptHeader == 0) {
        return tResourceID::Invalid();
    }
    tResourceID scriptId = inst->m_pCollideRecord->InstanceScriptId;
    if (scriptId == tResourceID::Invalid()) {
        return tResourceID::Invalid();
    }
    return mpScriptHeader->InstanceScriptData[scriptId.m_uiRID >> 8].Ids[entry];
}
#endif

