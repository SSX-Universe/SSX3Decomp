#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00251B50", MEM_totalunused);
#ifdef SKIP_ASM
// 95.79%: see docs/problematic_functions.md (_Unknown/func_00251B50 MEM_totalunused)
// The total free memory of a class (0 means the default class).
int MEM_totalunused(int classID)
{
    if (classID == 0) {
        classID = mb_default;
    }
    FREEBLOCK* block = D_004D2438[classID & 0x3F]->freehead.nextfree;
    int total;
    for (total = 0; block->signature != 0x4253; block = block->nextfree) {
        total += block->size - 16;
    }
    return total;
}
#endif
