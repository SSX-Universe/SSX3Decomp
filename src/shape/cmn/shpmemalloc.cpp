#include "common.h"
#include "shape.h"
#include "realmem.h"

// The allocator hooks, MEM_alloc, MEM_allocalign and MEM_free until SHAPE_setmemcallbacks changes them.
void* (*SHAPE_memalloc)(const char* name, int size, int flags) = MEM_alloc;
void* (*SHAPE_memallocalign)(const char* name, int size, int align, int offset, int flags) = MEM_allocalign;
void (*SHAPE_memfree)(void* block) = (void (*)(void*))MEM_free;

INCLUDE_ASM("shape/cmn/shpmemalloc", SHAPE_setmemcallbacks);
#ifdef SKIP_ASM
void SHAPE_setmemcallbacks(void* (*alloc)(const char* name, int size, int flags),
                   void* (*allocAlign)(const char* name, int size, int align, int offset, int flags),
                   void (*free)(void* block))
{
    SHAPE_memalloc = alloc;
    SHAPE_memallocalign = allocAlign;
    SHAPE_memfree = free;
}
#endif
