#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("bx/memman", cMemMan_initialize);

INCLUDE_ASM("bx/memman", internalAlloc__7cMemManUiUiUiUi);

INCLUDE_ASM("bx/memman", internalFree__7cMemManPv);

INCLUDE_ASM("bx/memman", func_00319B98);

INCLUDE_ASM("bx/memman", cMemMan_internalResizeBlock);

INCLUDE_ASM("bx/memman", validate__7cMemMan);
#ifdef SKIP_ASM
void cMemMan::validate()
{
    MUTEX_lock(&m_mutex);
    cMemBlockMan::validate();
    MUTEX_unlock(&m_mutex);
}
#endif

INCLUDE_RODATA("bx/memman", D_0048DA08);

