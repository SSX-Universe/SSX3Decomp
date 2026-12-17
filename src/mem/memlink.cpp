#include "common.h"
#include <stdio.h>
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2E50[] = "%s LINK";
#endif

INCLUDE_ASM("mem/memlink", MEMCLASS_link);
#ifdef SKIP_ASM
// Links a free block into the free list, which is kept in address order, searching from the nearer end (PSP name;
// inlined here).
inline void FREE_add(MEMCLASS* mc, MEMBLOCK* memblk)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(memblk);
    FREEBLOCK* next = &mc->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(memblk->next) - reinterpret_cast<char*>(memblk);
    if (reinterpret_cast<char*>(mc->freehead.nextfree) +
            (reinterpret_cast<char*>(mc->freehead.prevfree) - reinterpret_cast<char*>(mc->freehead.nextfree)) / 2 <
        reinterpret_cast<char*>(memblk)) {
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

// Adds a block of memory (size bytes at mem) to a memory class: the old high end block becomes a link block
// pointing at it, it holds a free block and a new high end block.
int MEMCLASS_link(int classID, char* mem, int size)
{
    char buf[256];
    MEMCLASS* cls = memclass[classID & 0x3F];
    int infosize = cls->infosize;
    int align = cls->align;
    char* end = mem + size;
    char* block = mem;
    block += infosize + sizeof(MEMBLOCK);
    block += align + 0x2F;
    block = reinterpret_cast<char*>(reinterpret_cast<int>(block) & -align);
    end -= infosize + 0x30;
    int flags = cls->flags;
    MEMBLOCK* freeBlock = reinterpret_cast<MEMBLOCK*>(block - sizeof(MEMBLOCK));
    MEMBLOCK* oldTop = cls->topblock;
    sprintf(buf, "%s LINK", cls->name);
    int linkFlags = flags | 0x8000;
    MEM_initblock(oldTop, buf, 0, infosize, linkFlags, oldTop->prev, reinterpret_cast<MEMBLOCK*>(mem));
    MEM_initblock(reinterpret_cast<MEMBLOCK*>(mem), buf, 0, infosize, linkFlags, oldTop, freeBlock);
    MEM_initblock(freeBlock, 0, end - reinterpret_cast<char*>(freeBlock) - sizeof(MEMBLOCK), infosize, flags,
                  reinterpret_cast<MEMBLOCK*>(mem), reinterpret_cast<MEMBLOCK*>(end));
    sprintf(buf, "%s HIGH", cls->name);
    MEM_initblock(reinterpret_cast<MEMBLOCK*>(end), buf, 0, infosize, flags | 0x8100, freeBlock, 0);
    cls->topblock = reinterpret_cast<MEMBLOCK*>(end);
    FREE_add(cls, freeBlock);
    return 1;
}
#endif
