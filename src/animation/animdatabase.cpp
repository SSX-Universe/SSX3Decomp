#include "common.h"
#include "animation/animdatabase.h"
#include "filesys.h"

INCLUDE_ASM("animation/animdatabase", gGenCacheBucket__Fii);

INCLUDE_ASM("animation/animdatabase", func_00311048);

INCLUDE_ASM("animation/animdatabase", func_00311088);

INCLUDE_ASM("animation/animdatabase", func_003110D0);

INCLUDE_ASM("animation/animdatabase", purgeChanCache__13cAnimDataBase);
#ifdef SKIP_ASM
void cAnimDataBase::purgeChanCache()
{
    for (int i = 0; i < kNumChanCaches; i++) {
        if (gChanCache[i]) {
            for (int slot = 0; slot < kNumChanCacheSlots; slot++) {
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

