#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/memblock", MEM_initblock);
#ifdef SKIP_ASM
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int unknown, int type, MEMBLOCK* prev, MEMBLOCK* next)
{
    block->signature = 0x424D;
    block->type = type;
    block->size = size;
    block->next = next;
    block->prev = prev;
    return size + sizeof(MEMBLOCK);
}
#endif

