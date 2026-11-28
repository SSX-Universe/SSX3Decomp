#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cAIFwdDiffCache_Init", Init__15cAIFwdDiffCachei);
#ifdef SKIP_ASM
// Allocates the cache and its hash table, and links the entries into a circular age queue.
void cAIFwdDiffCache::Init(int size)
{
    mCache = new ("AIFwdDiffCache", 0, 0) tAIFwdDiff[size];
    for (int i = 0; i < size; i++) {
        mCache[i].mNext = &mCache[i] + 1;
        mCache[i].mPrev = &mCache[i] - 1;
        mCache[i].mKey = 0xFFFFFFFF;
    }
    mCache[0].mPrev = mCache + size - 1;
    mCache[size - 1].mNext = mCache;
    mAgeQueue = mCache;
    mHashSize = 2 * size + 13;
    mPatchHash = new ("AIFwdDiffHash", 0x80000000, 0) tAIFwdDiff*[mHashSize];
}
#endif
