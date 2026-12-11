#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpmemalloc", SHAPE_setmemcallbacks);
#ifdef SKIP_ASM
void SHAPE_setmemcallbacks(void* (*alloc)(const char* name, int size, int flags),
                   void* (*allocAlign)(const char* name, int size, int align, int offset, int flags),
                   void (*free)(void* block))
{
    SHAPE_memalloc = alloc;
    SHAPE_memallocalign[0] = allocAlign;
    SHAPE_memfree[0] = free;
}
#endif
