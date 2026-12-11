#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/memfree", MEM_free);
#ifdef SKIP_ASM
// Frees a block from the memory manager; always succeeds.
int MEM_free(void* ptr)
{
    if (ptr)
    {
        delete[] (char*)ptr;
    }
    return 1;
}
#endif

INCLUDE_ASM("mem/memfree", func_002523D0);
#ifdef SKIP_ASM
// Links a block into its class's free list, which is kept in address order, searching from the nearer end
// (PSP name; inlined here).
inline void FREE_add(MEMCLASS* mem, MEMBLOCK* block)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
    FREEBLOCK* next = &mem->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(block->next) - reinterpret_cast<char*>(block);
    char* first = reinterpret_cast<char*>(mem->freehead.nextfree);
    char* last = reinterpret_cast<char*>(mem->freehead.prevfree);
    if (first + (last - first) / 2 < reinterpret_cast<char*>(block)) {
        do {
            prev = prev->prevfree;
        } while (free < prev);
        next = prev->nextfree;
    } else {
        do {
            next = next->nextfree;
        } while (next < free);
        prev = next->prevfree;
    }
    free->size = size;
    free->nextfree = next;
    free->prevfree = prev;
    prev->nextfree = free;
    next->prevfree = free;
    free->signature = 0x4246;
    free->type |= 0x4000;
}

// Frees a block (the real work of MEM_free): merges it with a free block before and after it, then links
// the result into the class's free list. Returns 1.
int func_002523D0(void* ptr)
{
    if (ptr) {
        MEMBLOCK* block = static_cast<MEMBLOCK*>(ptr) - 1;
        MEMCLASS* mem = memclass[block->type & 0x3F];
        if (mem->hasmutex) {
            MUTEX_lock(&mem->mutex);
        }
        MEMBLOCK* prev = block->prev;
        MEMBLOCK* next = block->next;
        if (prev->type & 0x4000) {
            FREEBLOCK* freePrev = reinterpret_cast<FREEBLOCK*>(prev);
            FREEBLOCK* before = freePrev->prevfree;
            FREEBLOCK* after = freePrev->nextfree;
            before->nextfree = after;
            after->prevfree = before;
            prev->signature = 0x424F;
            prev->type &= ~0x4000;
            block = prev;
            prev = block->prev;
            block->next = next;
            prev->next = block;
            next->prev = block;
        }
        if (next->type & 0x4000) {
            FREEBLOCK* freeNext = reinterpret_cast<FREEBLOCK*>(next);
            FREEBLOCK* before = freeNext->prevfree;
            FREEBLOCK* after = freeNext->nextfree;
            before->nextfree = after;
            after->prevfree = before;
            next->signature = 0x424F;
            next->type &= ~0x4000;
            next = next->next;
            block->prev = prev;
            block->next = next;
            next->prev = block;
        }
        int used = prev->size + MEM_tailsize(MEM_name(prev + 1), prev->type);
        if (used <= 7) {
            used = 8;
        }
        MEMBLOCK* end = reinterpret_cast<MEMBLOCK*>(
            reinterpret_cast<char*>(prev) + ((used + mem->defaultalign + 0xF) & -mem->defaultalign));
        if (block != end) {
            end->type = block->type;
            block = end;
            block->next = next;
            block->prev = prev;
            prev->next = block;
            next->prev = block;
        }
        FREE_add(mem, block);
        if (mem->hasmutex) {
            MUTEX_unlock(&mem->mutex);
        }
    }
    return 1;
}
#endif
