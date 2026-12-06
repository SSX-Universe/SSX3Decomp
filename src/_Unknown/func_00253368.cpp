#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253368", FREE_remove__FP8MEMBLOCK);
#ifdef SKIP_ASM
// Unlinks a block from its class's free list and marks it used.
void FREE_remove(MEMBLOCK* block)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
    FREEBLOCK* prev = free->prevfree;
    FREEBLOCK* next = free->nextfree;
    prev->nextfree = next;
    next->prevfree = prev;
    free->signature = 0x424F;
    free->type &= ~0x4000;
}
#endif
