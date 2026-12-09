#include "common.h"
#include "bx/memman.h"
#include "bx/dlmall.h"

INCLUDE_ASM("_Unknown/func_003199D0", totalUnused__7cMemMan);
#ifdef SKIP_ASM
unsigned int cMemMan::totalUnused()
{
    MUTEX_lock(&m_mutex);
    struct mallinfo info = TheDynamicMemMan.dlmallinfo();
    unsigned int unused = m_heapSize - info.uordblks;
    MUTEX_unlock(&m_mutex);
    return unused;
}
#endif
