#include "common.h"
#include "eekernel.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3300", SNDI_mutexalloc__Fv);
#ifdef SKIP_ASM
// Creates the sound library's mutex, unowned.
void SNDI_mutexalloc()
{
    volatile tUnknownSndPlatformState* state = &D_0050AD00;

    D_0050ACE0.maxCount = 20;
    state->Unknown1B14 = -1;
    D_0050ACE0.initCount = 1;
    state->Unknown1B18 = 0;
    state->Unknown1B10 = CreateSema(&D_0050ACE0);
}
#endif
