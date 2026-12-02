#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/aifwddiff.h"

INCLUDE_ASM("_Unknown/func_00327B30", RemoveFromHash__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// 78.91%: same logic; retail re-reads *link before stepping on. See docs/problematic_functions.md.
// Unlinks the entry with diff's key from its sorted hash chain (unused entries have key -1).
void cAIFwdDiffCache::RemoveFromHash(tAIFwdDiff* diff)
{
    unsigned int key = diff->mKey;
    if (key == 0xFFFFFFFF) {
        return;
    }
    tAIFwdDiff** link = &mPatchHash[key % mHashSize];
    tAIFwdDiff* cur = *link;
    if (cur == 0) {
        return;
    }
    while (!(key < cur->mKey)) {
        if (cur->mKey == key) {
            *link = cur->mHashLink;
            return;
        }
        link = &cur->mHashLink;
        cur = *link;
        if (cur == 0) {
            return;
        }
    }
}
#endif
