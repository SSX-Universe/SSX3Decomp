#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253100", FREE_find__FP8MEMCLASSii);
#ifdef SKIP_ASM
FREEBLOCK* FREE_find(MEMCLASS* mem, int size, int fromTop)
{
    FREEBLOCK* block = &mem->freehead;

    if (fromTop == 0) {
        do {
            block = block->nextfree;
        } while (block->size < size);
    } else {
        do {
            block = block->prevfree;
        } while (block->size < size);
    }
    return block->signature != 0x4253 ? block : 0;
}
#endif
