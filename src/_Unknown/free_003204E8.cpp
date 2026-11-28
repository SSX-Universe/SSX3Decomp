#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/free_003204E8", free__t13TMemContainer2Zt9TMemBlock1Ui256Ui512Pv);
#ifdef SKIP_ASM
template <class TBlock, unsigned int Count>
void TMemContainer<TBlock, Count>::free(void* p)
{
    *static_cast<TBlock**>(p) = m_freeList;
    m_freeList = static_cast<TBlock*>(p);
}

template void TMemContainer<TMemBlock<256>, 512>::free(void* p);
#endif
