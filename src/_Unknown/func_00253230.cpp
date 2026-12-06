#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253230", FREE_gettotalfree__FP8MEMCLASSi);
#ifdef SKIP_ASM
// The total free memory of a class, walking its free list from the bottom or, with fromTop, from the top.
int FREE_gettotalfree(MEMCLASS* mem, int fromTop)
{
    int total = 0;
    FREEBLOCK* block;
    if (!fromTop) {
        block = mem->freehead.nextfree;
        while (block->signature != 0x4253) {
            total += block->size - 16;
            block = block->nextfree;
        }
    } else {
        block = mem->freehead.prevfree;
        while (block->signature != 0x4253) {
            total += block->size - 16;
            block = block->prevfree;
        }
    }
    return total;
}
#endif
