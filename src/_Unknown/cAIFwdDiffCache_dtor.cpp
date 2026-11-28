#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"

INCLUDE_ASM("_Unknown/cAIFwdDiffCache_dtor", _$_15cAIFwdDiffCache);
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
