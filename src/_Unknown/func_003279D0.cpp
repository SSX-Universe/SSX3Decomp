#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"
#include "world/worldcache.h"

INCLUDE_ASM("_Unknown/func_003279D0", GetFwdDiff__15cAIFwdDiffCacheRC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// Returns the patch's cached forward differences. The hash chains are sorted by key; on a miss the
// oldest entry is taken from the age queue, rehashed under the patch's key and tesselated again.
void cAIFwdDiffCache::GetFwdDiff(const tPatchRecord& patch, tAIFwdDiff** diff)
{
    unsigned int key = patch.m_RID.m_ID;
    unsigned int hash = key % mHashSize;
    tAIFwdDiff* entry = mPatchHash[hash];

    while (entry) {
        if (key < entry->mKey) {
            break;
        }
        if (entry->mKey == key) {
            MoveToAgeQueueTail(entry);
            *diff = entry;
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
    *diff = entry;
}
#endif
