#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sflpffir8", SFILTER_lpfFIR8__FPviT0T0i);
#ifdef SKIP_ASM
// Passes the data on once the source, when there is one, has read some.
int SFILTER_lpfFIR8(void* pstate, int count, void* arg1, void* arg2, int requester)
{
    LPFSTATE* object = (LPFSTATE*)pstate;
    if (object->sfn.pfnnext) {
        int result = object->sfn.pfnnext->filterfn(object->sfn.pfnnext, count, arg2, arg1, object->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    SNDI_fir8(object->Fir, count, arg1, arg2);
    return count;
}
#endif

INCLUDE_ASM("snd/mix/sflpffir8", SFILTER_createLPFFIR8__FP8LPFSTATE);
#ifdef SKIP_ASM
int SFILTER_createLPFFIR8(LPFSTATE* object)
{
    object->sfn.filterfn = SFILTER_lpfFIR8;
    object->sfn.pfnnext = 0;
    object->sfn.pfnnext2 = 0;
    object->sfn.pfnprev1 = 0;
    object->sfn.pfnprev2 = 0;
    object->sfn.clean = 0;
    object->sfn.restorefn = 0;
    SNDI_fir8init(object->Fir);
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sflpffir8", SFILTER_modifyLPFFIR8__FP8LPFSTATEPi);
#ifdef SKIP_ASM
void SFILTER_modifyLPFFIR8(LPFSTATE* object, int* values)
{
    object->Cutoff = (float)(values[0] >> 8) * 2.0f / (float)(values[1] >> 8);
    calcFIRCoeffs(object->Fir, 2);
}
#endif
