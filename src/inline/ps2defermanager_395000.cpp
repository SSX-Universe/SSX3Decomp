// Out-of-line copies of the inlines in ps2defermanager.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00394ED0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2defermanager.h"
#endif
#include "render/ps2defermanager.h"

INCLUDE_ASM("inline/ps2defermanager_395000", Find__16cPS2DeferManagerPC14cDrawStateListG7cTexKeyUci);
#ifdef SKIP_ASM
// Looks up an entry in the hash bucket and moves it to the front of the chain (see ps2defermanager.h).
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
