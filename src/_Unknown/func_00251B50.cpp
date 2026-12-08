#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00251B50", MEM_totalunused);
#ifdef SKIP_ASM
// The total free memory of a class (0 means the default class).
int MEM_totalunused(int classID)
{
    if (classID == 0) {
        classID = mb_default;
    }
    FREEBLOCK* block = D_004D2438[classID & 0x3F]->freehead.nextfree;
    int total;
    for (total = 0; block->signature != 0x4253; block = block->nextfree) {
        // An empty do/while(0), as a macro compiled out of this build would leave (see MEM_largestunused): it
        // gives the aligned exit label and retail's nop before the return.
        do {
        } while (0);
        total += block->size - 16;
    }
    return total;
}
#endif
