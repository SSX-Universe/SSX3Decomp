#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/memstd", MEM_size);
#ifdef SKIP_ASM
// The size of an allocated block's data.
int MEM_size(void* ptr)
{
    return (static_cast<MEMBLOCK*>(ptr) - 1)->size;
}
#endif

INCLUDE_ASM("mem/memstd", func_00252650);

INCLUDE_ASM("mem/memstd", func_00252658);

INCLUDE_ASM("mem/memstd", func_00252660);

INCLUDE_ASM("mem/memstd", func_00252688);
