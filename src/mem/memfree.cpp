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

