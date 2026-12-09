#include "common.h"
#include "bx/blockman.h"

INCLUDE_ASM("_Unknown/func_00316C00", alloc__9cBlockMani);
#ifdef SKIP_ASM
// Takes a free block from the first pool whose blocks are big enough and still has one; 0 when none does.
void* cBlockMan::alloc(int size)
{
    for (int i = 0; i < NumGroups; i++) {
        if (Groups[i].Size >= size && Groups[i].FreeBlocks) {
            tMemBlock* block = Groups[i].FreeBlocks;
            Groups[i].FreeBlocks = block->Next;
            return block;
        }
    }
    return 0;
}
#endif
