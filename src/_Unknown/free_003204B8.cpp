#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/free_003204B8", free__t13TMemContainer2Zt9TMemBlock1Ui64Ui3200Pv);

#ifdef SKIP_ASM
// The 64-byte pool's copy of the template in bx/memblockman.h.
template void TMemContainer<TMemBlock<64>, 3200>::free(void* p);
#endif
