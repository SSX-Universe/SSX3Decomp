#include "common.h"
#include "render/ps2defermanager.h"

INCLUDE_ASM("_Unknown/cPS2DeferManager_Find", Find__16cPS2DeferManagerPC14cDrawStateListG7cTexKeyUci);
#ifdef SKIP_ASM
// Looks up an entry in the hash bucket and moves it to the front of the chain.
tUnknownDeferEntry* cPS2DeferManager::Find(const cDrawStateList* drawStateList, cTexKey texKey,
                                          unsigned char hash, int unknown)
{
    for (tUnknownDeferEntry** link = &Buckets[hash]; *link != 0; link = &(*link)->Next) {
        if ((*link)->isMatch(drawStateList, texKey, unknown)) {
            tUnknownDeferEntry* entry = *link;
            if (entry == Buckets[hash]) {
                return entry;
            }
            *link = entry->Next;
            entry->Next = Buckets[hash];
            Buckets[hash] = entry;
            return entry;
        }
    }
    return 0;
}
#endif
