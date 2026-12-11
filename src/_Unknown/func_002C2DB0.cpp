#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002C2DB0", func_002C2DB0);
#ifdef SKIP_ASM
// The allocate and free functions of this function table (unnamed; gameLinkAlloc and gameLinkFree copies).
void* istrAlloc(const char* name, int size, int temporary);
bool istrFree(void* block);

// A realloc of a link function table (unnamed; a copy of func_002C2940): allocates for a null block, frees for
// size 0, else moves the block with the memory manager locked.
extern "C" void* func_002C2DB0(void* block, const char* name, int size, int temporary)
{
    if (!block) {
        return istrAlloc(name, size, temporary);
    }
    if (!size) {
        istrFree(block);
        return 0;
    }
    MUTEX_lock(&cMemMan::m_mutex);
    block = resizeBlock(block, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif
