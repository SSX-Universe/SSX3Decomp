#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sfbpffir8", SFILTER_bpfFIR8__FPviT0T0i);
#ifdef SKIP_ASM
// Reads through the source when there is one, then passes the data on.
int SFILTER_bpfFIR8(void* pstate, int count, void* arg1, void* arg2, int requester)
{
    BPFSTATE* object = (BPFSTATE*)pstate;
    int result;
    if (object->sfn.pfnnext) {
        result = object->sfn.pfnnext->filterfn(object->sfn.pfnnext, count, arg2, arg1, object->sfn.requester);
        if (result <= 0) {
            return result;
        }
    } else {
        result = count;
    }
    SNDI_fir8(object->Fir, result, arg1, arg2);
    return result;
}
#endif

INCLUDE_ASM("snd/mix/sfbpffir8", SFILTER_createBPFFIR8__FP8BPFSTATE);
#ifdef SKIP_ASM
int SFILTER_createBPFFIR8(BPFSTATE* object)
{
    object->sfn.filterfn = SFILTER_bpfFIR8;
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

INCLUDE_ASM("snd/mix/sfbpffir8", SFILTER_modifyBPFFIR8__FP8BPFSTATEPi);
#ifdef SKIP_ASM
void SFILTER_modifyBPFFIR8(BPFSTATE* object, int* values)
{
    float x = (float)(values[0] >> 7);
    float y = (float)(values[1] >> 7);
    float divisor = (float)(values[2] >> 8);
    object->Low = x / divisor;
    object->High = y / divisor;
    calcFIRCoeffs(object->Fir, 4);
}
#endif
