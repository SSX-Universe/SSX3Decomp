#include "common.h"
#include "render/ps2defermanager.h"

INCLUDE_ASM("_Unknown/func_00394ED0", func_00394ED0__16cPS2DeferManagerPC10sDrawStateUc);
#ifdef SKIP_ASM
// Whether the first four words of two draw states are equal (the texture id word is not compared).
static inline int SameStateWords(const unsigned int* a, const unsigned int* b)
{
    unsigned int i;
    for (i = 0; i < 4; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

// Finds the draw state in the hash chain of the bucket, moving a hit to the front of its chain, or adds it as the next
// of StateSlots (no capacity check) and returns the entry (devvy: cPS2DeferManager::Find).
const cDrawStateList* cPS2DeferManager::func_00394ED0(const sDrawState* state, unsigned char hash)
{
    cDrawStateList** pp = &Unknown674A0[hash];
    while (*pp != 0) {
        cDrawStateList* entry = *pp;
        if (SameStateWords(reinterpret_cast<const unsigned int*>(&entry->mDrawState),
                           reinterpret_cast<const unsigned int*>(state))) {
            if (entry == Unknown674A0[hash]) {
                return entry;
            }
            *pp = entry->mpNext;
            entry->mpNext = Unknown674A0[hash];
            Unknown674A0[hash] = entry;
            return entry;
        }
        pp = &entry->mpNext;
    }
    cDrawStateList* entry = reinterpret_cast<cDrawStateList*>(&StateSlots[Unknown51480++]);
    entry->mDrawState = *state;
    entry->mpNext = Unknown674A0[hash];
    Unknown674A0[hash] = entry;
    return entry;
}
#endif
