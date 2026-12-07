#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/resize", func_00252718);
#ifdef SKIP_ASM
// Absorbs a free block that follows, moves the info after the data to the new end and frees what is left over.
void* func_00252718(void* data, int size)
{
    MEMBLOCK* block = reinterpret_cast<MEMBLOCK*>(data) - 1;
    int type = block->type;
    MEMCLASS* mem = D_004D2438[type & 0x3F];

    if (mem->hasmutex) {
        MUTEX_lock(&mem->mutex);
    }
    MEMBLOCK* next = block->next;
    if (next->type & 0x4000) {
        FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(next);
        FREEBLOCK* prevfree = free->prevfree;
        FREEBLOCK* nextfree = free->nextfree;
        prevfree->nextfree = nextfree;
        nextfree->prevfree = prevfree;
        free->signature = 0x424F;
        free->type &= ~0x4000;
        next = next->next;
        block->next = next;
        next->prev = block;
    }
    int used = size;
    if (used < 8) {
        if (used == -1) {
            used = 0x40000000;
        } else if (used >= 0) {
            used = 8;
        }
    }
    int info = func_00252960(0, type);
    int largest = reinterpret_cast<char*>(next) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK);
    used = ((used + info + 0xF + mem->defaultalign) & -mem->defaultalign) - sizeof(MEMBLOCK);
    if (largest < used) {
        used = largest;
        size = largest - info;
    }
    MEM_move(static_cast<char*>(data) + size, static_cast<char*>(data) + block->size, info);
    block->size = size;
    if (largest - used > 0x40) {
        MEMBLOCK* rest = reinterpret_cast<MEMBLOCK*>(static_cast<char*>(data) + (used + sizeof(MEMBLOCK)));
        MEM_initblock(rest, 0, 0, 0, 0, block, next);
        FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(rest);
        FREEBLOCK* nextfree = &mem->freehead;
        FREEBLOCK* prevfree = nextfree;
        int restsize = reinterpret_cast<char*>(rest->next) - reinterpret_cast<char*>(rest);
        char* first = reinterpret_cast<char*>(mem->freehead.nextfree);
        char* last = reinterpret_cast<char*>(mem->freehead.prevfree);
        if (first + (last - first) / 2 < reinterpret_cast<char*>(rest)) {
            do {
                prevfree = prevfree->prevfree;
            } while (free < prevfree);
            nextfree = prevfree->nextfree;
        } else {
            do {
                nextfree = nextfree->nextfree;
            } while (nextfree < free);
            prevfree = nextfree->prevfree;
        }
        free->size = restsize;
        free->nextfree = nextfree;
        free->prevfree = prevfree;
        prevfree->nextfree = free;
        nextfree->prevfree = free;
        free->signature = 0x4246;
        free->type |= 0x4000;
        next->prev = rest;
        block->next = rest;
    }
    if (mem->hasmutex) {
        MUTEX_unlock(&mem->mutex);
    }
    return data;
}
#endif

INCLUDE_ASM("mem/resize", func_00252960);
#ifdef SKIP_ASM
int func_00252960(const char* unknown, int type)
{
    return D_004D2438[type & 0x3F]->infosize;
}
#endif
