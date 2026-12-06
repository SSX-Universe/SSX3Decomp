#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/alloc_003202F8", alloc__t13TMemContainer2Zt9TMemBlock1Ui16Ui512Ui);
#ifdef SKIP_ASM
// The 16-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<16>, 512>::alloc(unsigned int align);
#endif
