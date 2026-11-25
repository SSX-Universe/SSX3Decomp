#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/meminit", MEM_initadr);
#ifdef SKIP_ASM
int MEM_initadr(char* mem, int size)
{
    return MEMCLASS_create(0, "RAM", (MEMCLASS*)mem, size, 0x40, 0x80, 0, 0, 0, 1);
}
#endif

