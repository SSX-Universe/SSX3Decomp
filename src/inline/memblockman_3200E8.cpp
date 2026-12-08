// Out-of-line copies of the inlines in memblockman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003200E0.
#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui8Ui256);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<8>, 256>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui16Ui512);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<16>, 512>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui32Ui768);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<32>, 768>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui64Ui3200);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<64>, 3200>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui128Ui1200);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<128>, 1200>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui256Ui512);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<256>, 512>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", __t13TMemContainer2Zt9TMemBlock1Ui512Ui256);
#ifdef SKIP_ASM
template TMemContainer<TMemBlock<512>, 256>::TMemContainer();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui8Ui256Ui);
#ifdef SKIP_ASM
// The 8-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<8>, 256>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui16Ui512Ui);
#ifdef SKIP_ASM
// The 16-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<16>, 512>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui32Ui768Ui);
#ifdef SKIP_ASM
// The 32-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<32>, 768>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui64Ui3200Ui);
#ifdef SKIP_ASM
// Not matching: the same template as the three small pools, which match, but with FreeList beyond a 16-bit
// offset retail reloads it after the test and lays the two paths out the other way round. See
// docs/problematic_functions.md.
// The 64-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<64>, 3200>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui128Ui1200Ui);
#ifdef SKIP_ASM
// Not matching: the same template as the three small pools, which match, but with FreeList beyond a 16-bit
// offset retail reloads it after the test and lays the two paths out the other way round. See
// docs/problematic_functions.md.
// The 128-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<128>, 1200>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui256Ui512Ui);
#ifdef SKIP_ASM
// Not matching: the same template as the three small pools, which match, but with FreeList beyond a 16-bit
// offset retail reloads it after the test and lays the two paths out the other way round. See
// docs/problematic_functions.md.
// The 256-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<256>, 512>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", alloc__t13TMemContainer2Zt9TMemBlock1Ui512Ui256Ui);
#ifdef SKIP_ASM
// Not matching: the same template as the three small pools, which match, but with FreeList beyond a 16-bit
// offset retail reloads it after the test and lays the two paths out the other way round. See
// docs/problematic_functions.md.
// The 512-byte pool's copy of the template in bx/memblockman.h.
template void* TMemContainer<TMemBlock<512>, 256>::alloc(unsigned int align);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui8Ui256Pv);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<8>, 256>::free(void*);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui16Ui512Pv);
#ifdef SKIP_ASM
// The 16-byte pool's copy of the template in bx/memblockman.h.
template void TMemContainer<TMemBlock<16>, 512>::free(void* p);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui32Ui768Pv);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<32>, 768>::free(void*);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui64Ui3200Pv);
#ifdef SKIP_ASM
// The 64-byte pool's copy of the template in bx/memblockman.h.
template void TMemContainer<TMemBlock<64>, 3200>::free(void* p);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui128Ui1200Pv);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<128>, 1200>::free(void* p);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui256Ui512Pv);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<256>, 512>::free(void* p);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", free__t13TMemContainer2Zt9TMemBlock1Ui512Ui256Pv);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<512>, 256>::free(void*);
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui8Ui256);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<8>, 256>::validate();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui16Ui512);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<16>, 512>::validate();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui32Ui768);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<32>, 768>::validate();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui64Ui3200);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<64>, 3200>::validate();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui128Ui1200);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<128>, 1200>::validate();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui256Ui512);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<256>, 512>::validate();
#endif

INCLUDE_ASM("inline/memblockman_3200E8", validate__t13TMemContainer2Zt9TMemBlock1Ui512Ui256);
#ifdef SKIP_ASM
template void TMemContainer<TMemBlock<512>, 256>::validate();
#endif
