#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/free_003204D0", free__t13TMemContainer2Zt9TMemBlock1Ui128Ui1200Pv);
#ifdef SKIP_ASM
template <class TBlock, unsigned int Count>
void TMemContainer<TBlock, Count>::free(void* p)
{
    *static_cast<TBlock**>(p) = m_freeList;
    m_freeList = static_cast<TBlock*>(p);
}

template void TMemContainer<TMemBlock<128>, 1200>::free(void* p);
#endif
