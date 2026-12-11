#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_UnknownLib/func_002526B8", MEM_resize__FPvUi);
#ifdef SKIP_ASM
void* MEM_resize(void* ptr, unsigned int size)
{
    MUTEX_lock(&cMemMan::m_mutex);
    void* result = resizeBlock(ptr, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return result;
}
#endif
