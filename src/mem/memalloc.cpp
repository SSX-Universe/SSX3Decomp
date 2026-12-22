#include "common.h"
#include "realmem.h"
#include "bx/memman.h"
#include "bx/meminfoman.h"

// This unit's .sdata.
int mb_default = 0;
int (*MEM_allocfailcallback)(const char* name, int size, int flags) = 0;

// The memory classes, by class number (MEM_alloc's type & 0x3F).
MEMCLASS* memclass[64];

INCLUDE_ASM("mem/memalloc", MEM_allocaligna__FPCciiiib);
#ifdef SKIP_ASM
void* MEM_allocaligna(const char* name, int size, int alignment, int hdrsize, int memtype, bool abortflag)
{
    // The alignment goes in the top byte of the flags as log2(align) - 2.
    int alignLog = memlog2(alignment) - 2 < 0 ? 0 : memlog2(alignment) - 2;
    return operator new[](size, name, memtype | (alignLog << 24) | 0x10000000, hdrsize);
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocaligna);
#ifdef SKIP_ASM
// Finds a free block (first fit, or with flag 0x200 the largest; flag 0x100 works from the top), places an
// aligned block in it and frees what is left over.
void* _MEM_allocaligna(const char* name, int size, int align, int offset, int flags, bool unknown)
{
    int type = flags ? flags : mb_default;
    MEMCLASS* mem = memclass[type & 0x3F];
    char* result = 0;
    int retry;
    int fromTop;

    if (size < 0) {
        return 0;
    }
    do {
        retry = 0;
        fromTop = type & 0x100;
        if (mem->hasmutex) {
            MUTEX_lock(&mem->mutex);
        }
        int alignmask = mem->defaultalign - 1;
        int blockmask;
        if (align == 0) {
            blockmask = alignmask;
            if (type & 0x400) {
                blockmask = mem->align - 1;
            }
        } else {
            blockmask = align - 1;
        }
        int info = MEM_tailsize(0, type);
        int header = blockmask + sizeof(MEMBLOCK);
        int length = size + info;
        if (length < 8) {
            length = 8;
        }
        int need = length + header;
        FREEBLOCK* head = &mem->freehead;
        FREEBLOCK* block;
        if (type & 0x200) {
            int largest = need - 1;
            if (largest < 0) {
                largest = 0;
            }
            FREEBLOCK* found = 0;
            if (!fromTop) {
                FREEBLOCK* walk = mem->freehead.nextfree;
                for (;;) {
                    if (largest < walk->size - 16) {
                        if (walk->signature == 0x4253) {
                            break;
                        }
                        found = walk;
                        largest = found->size - 16;
                    }
                    walk = walk->nextfree;
                }
            } else {
                FREEBLOCK* walk = mem->freehead.prevfree;
                for (;;) {
                    if (largest < walk->size - 16) {
                        if (walk->signature == 0x4253) {
                            break;
                        }
                        found = walk;
                        largest = found->size - 16;
                    }
                    walk = walk->prevfree;
                }
            }
            block = found;
        } else {
            FREEBLOCK* walk = head;
            if (!fromTop) {
                do {
                    walk = walk->nextfree;
                } while (walk->size < need);
            } else {
                do {
                    walk = walk->prevfree;
                } while (walk->size < need);
            }
            block = walk->signature != 0x4253 ? walk : 0;
        }
        if (block) {
            FREEBLOCK* prevfree = block->prevfree;
            FREEBLOCK* nextfree = block->nextfree;
            MEMBLOCK* rest = 0;
            int blocksize = block->size;
            prevfree->nextfree = nextfree;
            nextfree->prevfree = prevfree;
            block->signature = 0x424F;
            block->type &= ~0x4000;
            MEMBLOCK save;
            save.next = block->next;
            save.prev = block->prev;
            if (fromTop) {
                result = reinterpret_cast<char*>(
                    ((reinterpret_cast<int>(block) + blocksize - length + offset) & ~blockmask) - offset);
                rest = reinterpret_cast<MEMBLOCK*>(block);
            } else {
                char* start = reinterpret_cast<char*>(block) + (blockmask + sizeof(MEMBLOCK));
                result = reinterpret_cast<char*>(((reinterpret_cast<int>(start) + offset) & ~blockmask) - offset);
            }
            // The block handed out reuses `block`: retail keeps the found block and this one in the same saved
            // register (s0), which also spills size, align and offset as it does.
            block = reinterpret_cast<FREEBLOCK*>(reinterpret_cast<MEMBLOCK*>(result) - 1);
            block->next = save.next;
            block->prev = save.prev;
            if (blocksize - need > alignmask + 0x30) {
                if (fromTop) {
                    rest->next->prev = reinterpret_cast<MEMBLOCK*>(block);
                    block->next = rest->next;
                    block->prev = rest;
                    MEM_initblock(rest, 0, 0, 0, 0, rest->prev, reinterpret_cast<MEMBLOCK*>(block));
                    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(rest);
                    FREEBLOCK* after = &mem->freehead;
                    FREEBLOCK* before = after;
                    int restsize = reinterpret_cast<char*>(rest->next) - reinterpret_cast<char*>(rest);
                    char* first = reinterpret_cast<char*>(mem->freehead.nextfree);
                    char* last = reinterpret_cast<char*>(mem->freehead.prevfree);
                    if (first + (last - first) / 2 < reinterpret_cast<char*>(rest)) {
                        do {
                            before = before->prevfree;
                        } while (free < before);
                        after = before->nextfree;
                    } else {
                        do {
                            after = after->nextfree;
                        } while (after < free);
                        before = after->prevfree;
                    }
                    free->size = restsize;
                    free->nextfree = after;
                    free->prevfree = before;
                    before->nextfree = free;
                    after->prevfree = free;
                    free->signature = 0x4246;
                    free->type |= 0x4000;
                } else {
                    rest = reinterpret_cast<MEMBLOCK*>(
                        (reinterpret_cast<int>(result) + length + alignmask) & ~alignmask);
                    block->next->prev = rest;
                    block->prev->next = reinterpret_cast<MEMBLOCK*>(block);
                    MEM_initblock(rest, 0, 0, 0, 0, reinterpret_cast<MEMBLOCK*>(block), block->next);
                    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(rest);
                    FREEBLOCK* after = &mem->freehead;
                    FREEBLOCK* before = after;
                    int restsize = reinterpret_cast<char*>(rest->next) - reinterpret_cast<char*>(rest);
                    char* first = reinterpret_cast<char*>(mem->freehead.nextfree);
                    char* last = reinterpret_cast<char*>(mem->freehead.prevfree);
                    if (first + (last - first) / 2 < reinterpret_cast<char*>(rest)) {
                        do {
                            before = before->prevfree;
                        } while (free < before);
                        after = before->nextfree;
                    } else {
                        do {
                            after = after->nextfree;
                        } while (after < free);
                        before = after->prevfree;
                    }
                    free->size = restsize;
                    free->nextfree = after;
                    free->prevfree = before;
                    before->nextfree = free;
                    after->prevfree = free;
                    free->signature = 0x4246;
                    free->type |= 0x4000;
                    block->next = rest;
                }
            } else {
                block->next->prev = reinterpret_cast<MEMBLOCK*>(block);
                block->prev->next = reinterpret_cast<MEMBLOCK*>(block);
            }
            MEM_initblock(reinterpret_cast<MEMBLOCK*>(result) - 1, 0, size, mem->infosize, type, block->prev, block->next);
        } else if (MEM_allocfailcallback) {
            retry = MEM_allocfailcallback(0, size, type);
        }
        if (mem->hasmutex) {
            MUTEX_unlock(&mem->mutex);
        }
    } while (retry == 1);
    return result;
}
#endif

INCLUDE_ASM("mem/memalloc", MEM_allocalign);
#ifdef SKIP_ASM
void* MEM_allocalign(const char* name, int size, int align, int offset, int flags)
{
    return MEM_allocaligna(name, size, align, offset, flags, true);
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocalign);
#ifdef SKIP_ASM
void* _MEM_allocalign(const char* name, int size, int align, int offset, int flags)
{
    return _MEM_allocaligna(name, size, align, offset, flags, true);
}
#endif

INCLUDE_ASM("mem/memalloc", MEM_alloc);
#ifdef SKIP_ASM
void* MEM_alloc(const char* name, int size, int flags)
{
    return MEM_allocaligna(name, size, 0x80, 0, flags, true);
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_alloc);
#ifdef SKIP_ASM
void* _MEM_alloc(const char* name, int size, int flags)
{
    return _MEM_allocaligna(name, size, 0x80, 0, flags, true);
}
#endif

INCLUDE_ASM("mem/memalloc", MEM_allocz);
#ifdef SKIP_ASM
void* MEM_allocz(const char* name, int size, int flags)
{
    return MEM_allocaligna(name, size, 0, 0, flags, false);
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocz);
#ifdef SKIP_ASM
void* _MEM_allocz(const char* name, int size, int flags)
{
    return _MEM_allocaligna(name, size, 0, 0, flags, false);
}
#endif

INCLUDE_ASM("mem/memalloc", MEM_allocsize);
#ifdef SKIP_ASM
void* MEM_allocsize(int size)
{
    return MEM_allocaligna(0, size, 0, 0, 0, true);
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocsize);
#ifdef SKIP_ASM
void* _MEM_allocsize(int size)
{
    return _MEM_allocaligna(0, size, 0, 0, 0, true);
}
#endif

INCLUDE_ASM("mem/memalloc", func_002530A0);
#ifdef SKIP_ASM
void* func_002530A0(int size)
{
    return MEM_allocaligna(0, size, 0, 0, 0, false);
}
#endif

INCLUDE_ASM("mem/memalloc", func_002530D0);
#ifdef SKIP_ASM
void* func_002530D0(int size)
{
    return _MEM_allocaligna(0, size, 0, 0, 0, false);
}
#endif

INCLUDE_ASM("mem/memalloc", FREE_find__FP8MEMCLASSii);
#ifdef SKIP_ASM
FREEBLOCK* FREE_find(MEMCLASS* mem, int size, int fromTop)
{
    FREEBLOCK* block = &mem->freehead;

    if (fromTop == 0) {
        do {
            block = block->nextfree;
        } while (block->size < size);
    } else {
        do {
            block = block->prevfree;
        } while (block->size < size);
    }
    return block->signature != 0x4253 ? block : 0;
}
#endif

INCLUDE_ASM("mem/memalloc", FREE_findlargest__FP8MEMCLASSii);
#ifdef SKIP_ASM
// The largest free block whose data size is at least size (searching up or down the free list), or 0. The list
// head (signature 0x4253) has the largest size of all, so it ends the walk.
FREEBLOCK* FREE_findlargest(MEMCLASS* mem, int size, int fromTop)
{
    int largest = size - 1;
    FREEBLOCK* found = 0;
    FREEBLOCK* block;

    if (largest < 0) {
        largest = 0;
    }
    if (fromTop == 0) {
        block = mem->freehead.nextfree;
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
    } else {
        block = mem->freehead.prevfree;
        for (;;) {
            if (block->size - 0x10 > largest) {
                if (block->signature == 0x4253) {
                    break;
                }
                found = block;
                largest = found->size - 0x10;
            }
            block = block->prevfree;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("mem/memalloc", FREE_gettotalfree__FP8MEMCLASSi);
#ifdef SKIP_ASM
// The total free memory of a class, walking its free list from the bottom or, with fromTop, from the top.
int FREE_gettotalfree(MEMCLASS* mem, int fromTop)
{
    int total = 0;
    FREEBLOCK* block;
    if (!fromTop) {
        block = mem->freehead.nextfree;
        while (block->signature != 0x4253) {
            total += block->size - 16;
            block = block->nextfree;
        }
    } else {
        block = mem->freehead.prevfree;
        while (block->signature != 0x4253) {
            total += block->size - 16;
            block = block->prevfree;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("mem/memalloc", FREE_add__FP8MEMCLASSP8MEMBLOCK);
#ifdef SKIP_ASM
// Links a block into its class's free list, which is kept in address order, searching from the nearer end.
void FREE_add(MEMCLASS* mc, MEMBLOCK* memblk)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(memblk);
    FREEBLOCK* next = &mc->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(memblk->next) - reinterpret_cast<char*>(memblk);
    char* first = reinterpret_cast<char*>(mc->freehead.nextfree);
    char* last = reinterpret_cast<char*>(mc->freehead.prevfree);
    if (first + (last - first) / 2 < reinterpret_cast<char*>(memblk)) {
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
#endif

INCLUDE_ASM("mem/memalloc", FREE_remove__FP8MEMBLOCK);
#ifdef SKIP_ASM
// Unlinks a block from its class's free list and marks it used.
void FREE_remove(MEMBLOCK* block)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
    FREEBLOCK* prev = free->prevfree;
    FREEBLOCK* next = free->nextfree;
    prev->nextfree = next;
    next->prevfree = prev;
    free->signature = 0x424F;
    free->type &= ~0x4000;
}
#endif
