#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00251AC0", MEM_largestunused);
#ifdef SKIP_ASM
// Walks the class's free list for the largest block; the list head (signature 0x4253) has the largest size of
// all, so it ends the walk. Returns that block's size including its header, or 0.
int MEM_largestunused(int classID)
{
    int id = mb_default;
    FREEBLOCK* block;
    FREEBLOCK* found;
    int largest = 0;

    if (classID) {
        id = classID;
    }
    block = D_004D2438[id & 0x3F]->freehead.nextfree;
    found = 0;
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
    {
        int size = 0;

        if (found) {
            size = found->size;
        }
        // An empty do/while(0), as a macro compiled out of this build would leave; without it the code lacks
        // retail's nop before the return.
        do {
        } while (0);
        return size;
    }
}
#endif
