#include "common.h"
#include "realmem.h"

INCLUDE_ASM("realcore/system/cmn/memclear", MEM_clear);
#ifdef SKIP_ASM
void MEM_clear(void* dest, int count)
{
    MEM_fill(dest, 0, count);
}
#endif
