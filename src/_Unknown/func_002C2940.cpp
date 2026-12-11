#include "common.h"
#include "bx/memman.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2940", gameLinkRealloc);
#ifdef SKIP_ASM
// The GAMELINK realloc (unnamed): allocates for a null block, frees for size 0, else moves the block to the new
// size with the memory manager locked.
extern "C" void* gameLinkRealloc(void* block, const char* name, int size, int temporary)
{
    if (!block) {
        return gameLinkAlloc(name, size, temporary);
    }
    if (!size) {
        gameLinkFree(block);
        return 0;
    }
    MUTEX_lock(&cMemMan::m_mutex);
    block = resizeBlock(block, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif
