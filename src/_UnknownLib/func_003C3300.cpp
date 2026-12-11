#include "common.h"
#include "eekernel.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3300", SNDI_mutexalloc__Fv);
#ifdef SKIP_ASM
// Creates the sound library's mutex, unowned.
void SNDI_mutexalloc()
{
    volatile tUnknownSndPlatformState* state = &SndDrvPs2;

    snddrvmutexparam.maxCount = 20;
    state->Unknown1B14 = -1;
    snddrvmutexparam.initCount = 1;
    state->Unknown1B18 = 0;
    state->Unknown1B10 = CreateSema(&snddrvmutexparam);
}
#endif
