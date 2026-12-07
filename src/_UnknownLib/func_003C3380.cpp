#include "common.h"
#include "eekernel.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3380", SNDI_mutexlock__Fv);
#ifdef SKIP_ASM
void SNDI_mutexlock()
{
    int thread = GetThreadId();
    volatile tUnknownSndPlatformState* state = &D_0050AD00;

    if (state->Unknown1B14 == thread) {
        state->Unknown1B18++;
    } else {
        WaitSema(state->Unknown1B10);
        state->Unknown1B14 = thread;
        state->Unknown1B18++;
    }
}
#endif
