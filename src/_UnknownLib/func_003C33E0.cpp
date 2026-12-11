#include "common.h"
#include "eekernel.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C33E0", SNDI_mutexunlock__Fv);
#ifdef SKIP_ASM
void SNDI_mutexunlock()
{
    int thread = GetThreadId();
    volatile tUnknownSndPlatformState* state = &SndDrvPs2;
    if (state->Unknown1B14 == thread) {
        state->Unknown1B18--;
        if (state->Unknown1B18 == 0) {
            state->Unknown1B14 = -1;
        }
    }
    volatile tUnknownSndPlatformState* after = &SndDrvPs2;
    if (after->Unknown1B18 <= 0) {
        SignalSema(after->Unknown1B10);
    }
}
#endif
