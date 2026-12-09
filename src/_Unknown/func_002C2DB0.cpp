#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002C2DB0", func_002C2DB0);
#ifdef SKIP_ASM
// The allocate and free functions of this function table (unnamed; func_002C28C0 and func_002C28F8 copies).
void* func_002C2D30(const char* name, int size, int temporary);
bool func_002C2D68(void* block);

// A realloc of a link function table (unnamed; a copy of func_002C2940): allocates for a null block, frees for
// size 0, else moves the block with the memory manager locked.
extern "C" void* func_002C2DB0(void* block, const char* name, int size, int temporary)
{
    if (!block) {
        return func_002C2D30(name, size, temporary);
    }
    if (!size) {
        func_002C2D68(block);
        return 0;
    }
    MUTEX_lock(&cMemMan::m_mutex);
    block = func_00319BD8(block, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif
