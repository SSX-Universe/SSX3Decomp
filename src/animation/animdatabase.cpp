#include "common.h"
#include "bx/memman.h"
#include "animation/animdatabase.h"
#include "animation/dcmpmain.h"
#include "ai/rideranim.h"
#include "filesys.h"
#include <string.h>

// The channel caches of each part, and their least recently used entries.
tCmpChanCache* gChanCache[48];
tCmpChanCache* gChanCacheLRU[48];

INCLUDE_ASM("animation/animdatabase", gGenCacheBucket__Fii);
#ifdef SKIP_ASM
// The slots form a ring; the LRU pointer starts at the first.
tCmpChanCache* gGenCacheBucket(int partID, int numChan)
{
    gChanCache[partID] = new ("AnimChanCache", 0x20000000, 0) tCmpChanCache[20];
    for (int i = 0; i < 20; i++) {
        gChanCache[partID][i].next = &gChanCache[partID][i] + 1;
        gChanCache[partID][i].prev = &gChanCache[partID][i] - 1;
        gChanCache[partID][i].animChunk = 0;
        gChanCache[partID][i].cmpAccess.mChannels = new ("AnimChanCache", 0x20000000, 0) tCmpChannel[numChan];
    }
    gChanCache[partID][0].prev = &gChanCache[partID][19];
    gChanCache[partID][19].next = &gChanCache[partID][0];
    return gChanCacheLRU[partID] = gChanCache[partID];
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
cAdfDataSource::cAdfDataSource(const char* fn)
{
    Data = FILE_loadpack(fn, 0);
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
#ifdef SKIP_ASM
// Finds the chunk that holds the frame and decompresses it, through the part's channel cache: a cached chunk's
// slot is moved to the back of the LRU ring, an uncached one takes the least recently used slot.
void cAdfDataSource::getFramePartData(float* dest, const tAnimSourceFrame* frame, int part, int start, int len) const
{
    const tAdfAnimHeader* anim = &Anims[frame->AnimID.AnimID];
    float time = frame->Time * 30.0f;
    float lastFrame = anim->mNumAnimFrames - 1;
    int chunkIndex;
    int framesPerChunk;
    if (lastFrame <= time) {
        time = lastFrame;
        framesPerChunk = anim->mNumFramesPerChunk;
        chunkIndex = anim->mNumChunksPerPart - 1;
    } else {
        chunkIndex = (int)time / (anim->mNumFramesPerChunk - 1);
        framesPerChunk = anim->mNumFramesPerChunk;
    }
    tAdfAnimChunk* chunk = Chunks + anim->mAnimChunkIndex + part * anim->mNumChunksPerPart + chunkIndex;
    time -= (float)(chunkIndex * (framesPerChunk - 1));
    int numChannels = ChannelData[chunk->mChannelIndex];
    if (numChannels < len) {
        len = numChannels;
    }
    int bucket = chunk->mPartID;
    tCmpChanCache* slot;
    if (chunk->mCacheSlot != 0xFF) {
        slot = &gChanCache[bucket][chunk->mCacheSlot];
        if (slot == gChanCacheLRU[bucket]) {
            gChanCacheLRU[bucket] = slot->next;
        } else if (gChanCacheLRU[bucket]->prev != slot) {
            slot->prev->next = slot->next;
            slot->next->prev = slot->prev;
            slot->prev = gChanCacheLRU[bucket]->prev;
            slot->next = gChanCacheLRU[bucket];
            gChanCacheLRU[bucket]->prev->next = slot;
            gChanCacheLRU[bucket]->prev = slot;
        }
        dcmpGetFrame(&slot->cmpAccess, time, start, len, dest);
        return;
    }
    slot = gChanCacheLRU[bucket];
    int index;
    if (slot != 0 && slot->animChunk != 0) {
        index = slot->animChunk->mCacheSlot;
        slot->animChunk->mCacheSlot = 0xFF;
    } else {
        if (slot == 0) {
            slot = gGenCacheBucket(bucket, numChannels);
        }
        index = slot - gChanCache[bucket];
    }
    chunk->mCacheSlot = index;
    slot->animChunk = chunk;
    gChanCacheLRU[bucket] = slot->next;
    dcmpInitFrameAccessor(&slot->cmpAccess, ChannelData + chunk->mChannelIndex, chunk->mNumChunkFrames);
    dcmpGetFrame(&slot->cmpAccess, time, start, len, dest);
}
#endif

INCLUDE_RODATA("animation/animdatabase", D_00489D50);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cAnimDataBase* cAnimDataBase::TheAnimDataBase = 0;
// cRiderAnimBase's static member is defined here, not in animation/rideranimbase: retail has it right after
// TheAnimDataBase (0x004A3DFC), in this unit's 4-aligned small data, before rideranimbase's 8-aligned strings.
cAIAnimEventMap* cRiderAnimBase::AIAnimEventMap = 0;
#endif
