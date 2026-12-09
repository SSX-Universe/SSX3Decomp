#include "common.h"
#include "bx/memman.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2940", func_002C2940);
#ifdef SKIP_ASM
// The GAMELINK realloc (unnamed): allocates for a null block, frees for size 0, else moves the block to the new
// size with the memory manager locked.
extern "C" void* func_002C2940(void* block, const char* name, int size, int temporary)
{
    if (!block) {
        return func_002C28C0(name, size, temporary);
    }
    if (!size) {
        func_002C28F8(block);
        return 0;
    }
    MUTEX_lock(&cMemMan::m_mutex);
    block = func_00319BD8(block, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif
