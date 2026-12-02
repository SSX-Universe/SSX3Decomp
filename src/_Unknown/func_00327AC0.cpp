#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"

INCLUDE_ASM("_Unknown/func_00327AC0", MoveToAgeQueueTail__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// The age queue is circular: mAgeQueue is the oldest entry and its mPrev the newest. Moving the head just
// advances the queue; otherwise the entry is unlinked and put back in front of the head (the tail).
void cAIFwdDiffCache::MoveToAgeQueueTail(tAIFwdDiff* diff)
{
    if (mAgeQueue == diff) {
        mAgeQueue = diff->mNext;
        return;
    }
    if (mAgeQueue->mPrev == diff) {
        return;
    }
    diff->mPrev->mNext = diff->mNext;
    diff->mNext->mPrev = diff->mPrev;
    diff->mPrev = mAgeQueue->mPrev;
    diff->mNext = mAgeQueue;
    mAgeQueue->mPrev->mNext = diff;
    mAgeQueue->mPrev = diff;
}
#endif
