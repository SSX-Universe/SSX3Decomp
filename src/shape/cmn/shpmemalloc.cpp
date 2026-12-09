#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpmemalloc", func_003B4458);
#ifdef SKIP_ASM
void func_003B4458(void* (*alloc)(const char* name, int size, int flags),
                   void* (*allocAlign)(const char* name, int size, int align, int offset, int flags),
                   void (*free)(void* block))
{
    SHAPE_memalloc = alloc;
    SHAPE_memallocalign[0] = allocAlign;
    SHAPE_memfree[0] = free;
}
#endif
