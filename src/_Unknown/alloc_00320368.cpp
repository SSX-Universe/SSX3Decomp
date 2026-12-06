#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("_Unknown/alloc_00320368", alloc__t13TMemContainer2Zt9TMemBlock1Ui64Ui3200Ui);
#ifdef SKIP_ASM
// Not matching: the same template as the three small pools, which match, but with FreeList beyond a 16-bit
// offset retail reloads it after the test and lays the two paths out the other way round. See
// docs/problematic_functions.md.
// The 64-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<64>, 3200>::alloc(unsigned int align);
#endif
