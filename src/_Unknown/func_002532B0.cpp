#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002532B0", FREE_add__FP8MEMCLASSP8MEMBLOCK);
#ifdef SKIP_ASM
// Links a block into its class's free list, which is kept in address order, searching from the nearer end.
void FREE_add(MEMCLASS* mem, MEMBLOCK* block)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
    FREEBLOCK* next = &mem->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(block->next) - reinterpret_cast<char*>(block);
    char* first = reinterpret_cast<char*>(mem->freehead.nextfree);
    char* last = reinterpret_cast<char*>(mem->freehead.prevfree);
    if (first + (last - first) / 2 < reinterpret_cast<char*>(block)) {
        do {
            prev = prev->prevfree;
        } while (free < prev);
        next = prev->nextfree;
    } else {
        do {
            next = next->nextfree;
        } while (next < free);
        prev = next->prevfree;
    }
    free->size = size;
    free->nextfree = next;
    free->prevfree = prev;
    prev->nextfree = free;
    next->prevfree = free;
    free->signature = 0x4246;
    free->type |= 0x4000;
}
#endif
