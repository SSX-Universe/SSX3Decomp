#include "common.h"
#include "bx/memman.h"
#include "animation/animdatabase.h"
#include "filesys.h"
#include <string.h>

INCLUDE_ASM("animation/animdatabase", gGenCacheBucket__Fii);
#ifdef SKIP_ASM
// The slots form a ring; the LRU pointer starts at the first.
tCmpChanCache* gGenCacheBucket(int bucket, int numChannels)
{
    gChanCache[bucket] = new ("AnimChanCache", 0x20000000, 0) tCmpChanCache[20];
    for (int i = 0; i < 20; i++) {
        gChanCache[bucket][i].next = &gChanCache[bucket][i] + 1;
        gChanCache[bucket][i].prev = &gChanCache[bucket][i] - 1;
        gChanCache[bucket][i].animChunk = 0;
        gChanCache[bucket][i].cmpAccess.mChannels = new ("AnimChanCache", 0x20000000, 0) tCmpChannel[numChannels];
    }
    gChanCache[bucket][0].prev = &gChanCache[bucket][19];
    gChanCache[bucket][19].next = &gChanCache[bucket][0];
    return gChanCacheLRU[bucket] = gChanCache[bucket];
}
#endif

INCLUDE_ASM("animation/animdatabase", __13cAnimDataBase);
#ifdef SKIP_ASM
cAnimDataBase::cAnimDataBase()
{
    TheAnimDataBase = this;
    memset(DataSources, 0, sizeof(DataSources));
    initChanCache();
}
#endif

INCLUDE_ASM("animation/animdatabase", _$_13cAnimDataBase);
#ifdef SKIP_ASM
cAnimDataBase::~cAnimDataBase()
{
    TheAnimDataBase = 0;
    purgeChanCache();
}
#endif

INCLUDE_ASM("animation/animdatabase", initChanCache__13cAnimDataBase);
#ifdef SKIP_ASM
void cAnimDataBase::initChanCache()
{
    for (int i = 0; i < 48; i++) {
        gChanCache[i] = 0;
        gChanCacheLRU[i] = 0;
    }
}
#endif

INCLUDE_ASM("animation/animdatabase", purgeChanCache__13cAnimDataBase);
#ifdef SKIP_ASM
void cAnimDataBase::purgeChanCache()
{
    for (int i = 0; i < 48; i++) {
        if (gChanCache[i]) {
            for (int slot = 0; slot < 20; slot++) {
                if (gChanCache[i][slot].animChunk) {
                    gChanCache[i][slot].animChunk->mCacheSlot = 0xFF;
                }
                if (gChanCache[i][slot].cmpAccess.mChannels) {
                    delete[] gChanCache[i][slot].cmpAccess.mChannels;
                }
            }
            delete[] gChanCache[i];
            gChanCache[i] = 0;
            gChanCacheLRU[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("animation/animdatabase", __14cAdfDataSourcePv);
#ifdef SKIP_ASM
cAdfDataSource::cAdfDataSource(void* data)
{
    Data = 0;
    populateFromData(data);
}
#endif

INCLUDE_ASM("animation/animdatabase", __14cAdfDataSourcePCc);
#ifdef SKIP_ASM
cAdfDataSource::cAdfDataSource(const char* fileName)
{
    Data = FILE_loadpack(fileName, 0);
    populateFromData(Data);
}
#endif

INCLUDE_ASM("animation/animdatabase", populateFromData__14cAdfDataSourcePv);
#ifdef SKIP_ASM
void cAdfDataSource::populateFromData(void* data)
{
    tAdfArchive* archive = (tAdfArchive*)data;
    Archive = archive;
    Anims = (tAdfAnimHeader*)(archive + 1);
    Chunks = (tAdfAnimChunk*)((char*)archive + archive->AnimChunkOffset);
    Tags = (tAdfTag*)((char*)archive + archive->TagOffset);
    ChannelData = (unsigned char*)archive + archive->ChannelOffset;
}
#endif

INCLUDE_ASM("animation/animdatabase", _$_14cAdfDataSource);
#ifdef SKIP_ASM
cAdfDataSource::~cAdfDataSource()
{
    if (Data) {
        delete[] static_cast<char*>(Data);
    }
}
#endif

INCLUDE_ASM("animation/animdatabase", getFramePartData__C14cAdfDataSourcePfPC16tAnimSourceFrameiii);

