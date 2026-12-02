#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"

INCLUDE_ASM("_Unknown/func_00327BB0", AddToHash__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// 89.70%: same code, but GCC rotates the loop (an extra b/lw before it). See docs/problematic_functions.md.
// Each hash chain is kept sorted by key.
void cAIFwdDiffCache::AddToHash(tAIFwdDiff* diff)
{
    tAIFwdDiff** link = &mPatchHash[diff->mKey % mHashSize];
    tAIFwdDiff* cur;
    while ((cur = *link) != 0 && !(diff->mKey < cur->mKey)) {
        link = &cur->mHashLink;
    }
    *link = diff;
    diff->mHashLink = cur;
}
#endif
