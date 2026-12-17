#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/memblock", MEM_initblock);
#ifdef SKIP_ASM
int MEM_initblock(MEMBLOCK* memblk, const char* name, int datasize, int infosize, int memtype, MEMBLOCK* prev, MEMBLOCK* next)
{
    memblk->signature = 0x424D;
    memblk->type = memtype;
    memblk->size = datasize;
    memblk->next = next;
    memblk->prev = prev;
    return datasize + sizeof(MEMBLOCK);
}
#endif

