#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002526B8", func_002526B8__FPvUi);
#ifdef SKIP_ASM
void* func_002526B8(void* ptr, unsigned int size)
{
    MUTEX_lock(&cMemMan::m_mutex);
    void* result = func_00319BD8(ptr, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return result;
}
#endif
