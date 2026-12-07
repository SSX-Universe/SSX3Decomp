#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253170", FREE_findlargest__FP8MEMCLASSii);
#ifdef SKIP_ASM
// The largest free block whose data size is at least size (searching up or down the free list), or 0. The list
// head (signature 0x4253) has the largest size of all, so it ends the walk.
FREEBLOCK* FREE_findlargest(MEMCLASS* mem, int size, int fromTop)
{
    int largest = size - 1;
    FREEBLOCK* found = 0;
    FREEBLOCK* block;

    if (largest < 0) {
        largest = 0;
    }
    if (fromTop == 0) {
        block = mem->freehead.nextfree;
        for (;;) {
            if (block->size - 0x10 > largest) {
                if (block->signature == 0x4253) {
                    break;
                }
                found = block;
                largest = found->size - 0x10;
            }
            block = block->nextfree;
        }
    } else {
        block = mem->freehead.prevfree;
        for (;;) {
            if (block->size - 0x10 > largest) {
                if (block->signature == 0x4253) {
                    break;
                }
                found = block;
                largest = found->size - 0x10;
            }
            block = block->prevfree;
        }
    }
    return found;
}
#endif
