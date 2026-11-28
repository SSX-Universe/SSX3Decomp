#include "common.h"
#include "intersect/bxnash.h"

INCLUDE_ASM("_Unknown/cAIFwdDiffCache_ctor", __15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::cAIFwdDiffCache()
{
    mCache = 0;
    mAgeQueue = 0;
    mPatchHash = 0;
    mHashSize = 0;
}
#endif
