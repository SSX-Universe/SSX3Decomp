#include "common.h"
#include "eekernel.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3358", SNDI_mutexfree__Fv);
#ifdef SKIP_ASM
void SNDI_mutexfree()
{
    volatile tUnknownSndPlatformState* state = &SndDrvPs2;
    DeleteSema(state->Unknown1B10);
}
#endif
