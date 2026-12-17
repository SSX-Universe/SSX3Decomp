#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"
#include "bx/memman.h"
#include "world/worldcache.h"
#include "render/vu0patch.h"

INCLUDE_ASM("intersect/aifwddiff", __15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::cAIFwdDiffCache()
{
    mCache = 0;
    mAgeQueue = 0;
    mPatchHash = 0;
    mHashSize = 0;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", _$_15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::~cAIFwdDiffCache()
{
    if (mCache != 0) {
        delete[] mCache;
    }
    if (mPatchHash != 0) {
        delete[] mPatchHash;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", Init__15cAIFwdDiffCachei);
#ifdef SKIP_ASM
// Allocates the cache and its hash table, and links the entries into a circular age queue.
void cAIFwdDiffCache::Init(int num)
{
    mCache = new ("AIFwdDiffCache", 0, 0) tAIFwdDiff[num];
    for (int i = 0; i < num; i++) {
        mCache[i].mNext = &mCache[i] + 1;
        mCache[i].mPrev = &mCache[i] - 1;
        mCache[i].mKey = 0xFFFFFFFF;
    }
    mCache[0].mPrev = mCache + num - 1;
    mCache[num - 1].mNext = mCache;
    mAgeQueue = mCache;
    mHashSize = 2 * num + 13;
    mPatchHash = new ("AIFwdDiffHash", 0x80000000, 0) tAIFwdDiff*[mHashSize];
}
#endif

INCLUDE_ASM("intersect/aifwddiff", GetFwdDiff__15cAIFwdDiffCacheRC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// Returns the patch's cached forward differences. The hash chains are sorted by key; on a miss the
// oldest entry is taken from the age queue, rehashed under the patch's key and tesselated again.
void cAIFwdDiffCache::GetFwdDiff(const tPatchRecord& patch, tAIFwdDiff** ppFwdDiff)
{
    unsigned int key = patch.m_RID.m_uiRID;
    unsigned int hash = key % mHashSize;
    tAIFwdDiff* entry = mPatchHash[hash];

    while (entry) {
        if (key < entry->mKey) {
            break;
        }
        if (entry->mKey == key) {
            MoveToAgeQueueTail(entry);
            *ppFwdDiff = entry;
            return;
        }
        entry = entry->mHashLink;
    }

    entry = mAgeQueue;
    RemoveFromHash(entry);
    entry->mKey = key;
    AddToHash(entry);
    mAgeQueue = entry->mNext;
    TesselatePatch(patch, entry);
    *ppFwdDiff = entry;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", MoveToAgeQueueTail__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// The age queue is circular: mAgeQueue is the oldest entry and its mPrev the newest. Moving the head just
// advances the queue; otherwise the entry is unlinked and put back in front of the head (the tail).
void cAIFwdDiffCache::MoveToAgeQueueTail(tAIFwdDiff* node)
{
    if (mAgeQueue == node) {
        mAgeQueue = node->mNext;
        return;
    }
    if (mAgeQueue->mPrev == node) {
        return;
    }
    node->mPrev->mNext = node->mNext;
    node->mNext->mPrev = node->mPrev;
    node->mPrev = mAgeQueue->mPrev;
    node->mNext = mAgeQueue;
    mAgeQueue->mPrev->mNext = node;
    mAgeQueue->mPrev = node;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", RemoveFromHash__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Unlinks the entry with diff's key from its sorted hash chain (unused entries have key -1). The PSP build's
// loop shape: cur is taken inside a top-tested loop and a larger key breaks out (to an assert there).
void cAIFwdDiffCache::RemoveFromHash(tAIFwdDiff* node)
{
    if (node->mKey == 0xFFFFFFFF) {
        return;
    }
    unsigned int key = node->mKey;
    tAIFwdDiff** link = &mPatchHash[key % mHashSize];
    while (*link) {
        tAIFwdDiff* cur = *link;
        if (key < cur->mKey) {
            break;
        }
        if (cur->mKey == key) {
            *link = cur->mHashLink;
            return;
        }
        link = &(*link)->mHashLink;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", AddToHash__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Each hash chain is kept sorted by key.
void cAIFwdDiffCache::AddToHash(tAIFwdDiff* anode)
{
    unsigned int key = anode->mKey;
    tAIFwdDiff** link = &mPatchHash[key % mHashSize];
    tAIFwdDiff* cur;
    for (;;) {
        cur = *link;
        if (cur == 0 || key < cur->mKey) {
            *link = anode;
            anode->mHashLink = cur;
            return;
        }
        link = &cur->mHashLink;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", TesselatePatch__15cAIFwdDiffCacheRC12tPatchRecordP10tAIFwdDiff);
#ifdef SKIP_ASM
// Runs the patch's basis through the VU0 tesselation program, resets the cells while it runs, then copies the
// 10 x 10 points back (PSP name; the PSP evaluates the patch in C).
void cAIFwdDiffCache::TesselatePatch(const tPatchRecord& patch, tAIFwdDiff* node)
{
    tVu0Patch* vu0 = &gVu0Patch;
    vu0->LoadBasis(&patch.m_fBm0);
    InitializeCache(node);
    vu0->GetVi1();
    vu0->ReadResults(node->mVertex[0]);
}
#endif

INCLUDE_ASM("intersect/aifwddiff", InitializeCache__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Marks every cell of the patch as not yet computed.
void cAIFwdDiffCache::InitializeCache(tAIFwdDiff* node)
{
    tAIFwdInfo* info = &node->mInfo[0][0];
    int n = 80;
    do {
        info->mNorm0.Vector.X = 1.0e10f;
        info->mNorm1.Vector.X = 1.0e10f;
        info->mMin.Vector.X = 1.0e10f;
        info++;
    } while (n-- > 0);
    info = &node->mLowInfo[0][0];
    n = 8;
    do {
        info->mNorm0.Vector.X = 1.0e10f;
        info->mNorm1.Vector.X = 1.0e10f;
        info->mMin.Vector.X = 1.0e10f;
        info++;
    } while (n-- > 0);
}
#endif

INCLUDE_RODATA("intersect/aifwddiff", D_0048E4F8);

INCLUDE_RODATA("intersect/aifwddiff", D_0048E508);

