#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/alloc", alloc__t13TMemContainer2Zt9TMemBlock1Ui8Ui256Ui);
#ifdef SKIP_ASM
// The 8-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<8>, 256>::alloc(unsigned int align);
#endif
