#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/alloc_00320330", alloc__t13TMemContainer2Zt9TMemBlock1Ui32Ui768Ui);
#ifdef SKIP_ASM
// The 32-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<32>, 768>::alloc(unsigned int align);
#endif
