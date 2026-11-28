#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/free_00320498", free__t13TMemContainer2Zt9TMemBlock1Ui16Ui512Pv);
#ifdef SKIP_ASM
// The 16-byte pool's copy of the template in bx/memblockman.h.
template void TMemContainer<TMemBlock<16>, 512>::free(void* p);
#endif
