#include "common.h"
#include <stdio.h>
#include <string.h>
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2E38[] = "%s LOW";
#endif

INCLUDE_ASM("mem/memclass", func_002516F0);
#ifdef SKIP_ASM
void func_002516F0(void)
{
    MEM_fill(memclass, 0, sizeof(memclass));
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_create);
#ifdef SKIP_ASM
// Links a block into its class's free list, which is kept in address order, searching from the nearer end
// (PSP name; inlined here).
inline void FREE_add(MEMCLASS* mc, MEMBLOCK* memblk)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(memblk);
    FREEBLOCK* next = &mc->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(memblk->next) - reinterpret_cast<char*>(memblk);
    if (&mc->freehead < free) {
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

// Lays out a heap over the memory: a low block holding the class, one free block and a high end block.
// Returns the free block's size.
int MEMCLASS_create(int classID, const char* name, MEMCLASS* mem, int size, int minBlock, int alignment,
                    int headerSize, int arg8, int arg9, int lock)
{
    char buf[256];
    int flags = classID;
    if (arg8) {
        flags |= 0x2000;
    }
    if (arg9) {
        flags |= 0x1000;
    }
    MEMBLOCK* bottom = reinterpret_cast<MEMBLOCK*>(mem);
    MEMCLASS* cls = reinterpret_cast<MEMCLASS*>(bottom + 1);
    MEMBLOCK* block = reinterpret_cast<MEMBLOCK*>(((reinterpret_cast<int>(reinterpret_cast<char*>(bottom) + (headerSize + 0x60)) + 0x30 + (alignment - 1)) & -alignment) - 0x10);
    MEMBLOCK* top = reinterpret_cast<MEMBLOCK*>(reinterpret_cast<char*>(bottom) + size - (headerSize + 0x30));
    sprintf(buf, "%s LOW", name);
    MEM_initblock(bottom, buf, sizeof(MEMCLASS), headerSize, flags | 0x8000, 0, block);
    MEM_initblock(block, 0, reinterpret_cast<char*>(top) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK),
                  headerSize, flags, bottom, top);
    sprintf(buf, "%s HIGH", name);
    MEM_initblock(top, buf, 0, headerSize, flags | 0x8100, block, 0);
    memclass[classID & 0x3F] = cls;
    MEM_fill(cls, 0, sizeof(MEMCLASS));
    strcpy(cls->name, name);
    cls->bottomblock = bottom;
    cls->topblock = top;
    cls->bottomblock->signature = 0x4253;
    cls->topblock->signature = 0x4253;
    cls->freehead.signature = 0x4253;
    cls->freehead.nextfree = &cls->freehead;
    cls->freehead.prevfree = &cls->freehead;
    cls->freehead.size = 0x7FFFFFFF;
    cls->defaultalign = minBlock;
    cls->align = alignment;
    cls->infosize = headerSize;
    cls->flags = flags;
    cls->hasmutex = 0;
    FREE_add(cls, block);
    if (lock) {
        MUTEX_create(&cls->mutex);
        cls->hasmutex = 1;
    }
    return block->size;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_remove);
#ifdef SKIP_ASM
// Removes a memory class and frees its class ID. One exit with a result local, which is what puts the
// table address ahead of the ra save as retail has it.
int MEMCLASS_remove(int classID)
{
    MEMCLASS* mem;
    int result = 0;
    classID &= 0x3F;
    mem = memclass[classID];
    if (mem) {
        if (mem->hasmutex) {
            MUTEX_destroy(&mem->mutex);
        }
        MEM_fill(mem, 0, sizeof(MEMCLASS));
        memclass[classID] = 0;
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_purge);
#ifdef SKIP_ASM
int MEMCLASS_purge(int classID)
{
    int result = 1;
    for (MEMBLOCK* block = memclass[classID & 0x3F]->bottomblock; block && result; block = block->next) {
        if (!(block->type & 0xC000)) {
            result = MEM_free(block + 1);
        }
    }
    return result;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_getfree);
#ifdef SKIP_ASM
// The first unused class ID from 2 up.
int MEMCLASS_getfree(void)
{
    int i;
    for (i = 2; i < 64 && memclass[i] != 0; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_largestunused);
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
    block = memclass[id & 0x3F]->freehead.nextfree;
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

INCLUDE_ASM("mem/memclass", MEM_totalunused);
#ifdef SKIP_ASM
// The total free memory of a class (0 means the default class).
int MEM_totalunused(int classID)
{
    if (classID == 0) {
        classID = mb_default;
    }
    FREEBLOCK* block = memclass[classID & 0x3F]->freehead.nextfree;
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
