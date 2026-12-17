#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/sflpf", SFILTER_lpfRC__FPviT0T0i);
#ifdef SKIP_ASM
int SFILTER_lpfRC(void* pstate, int outputframes, void* psrcp, void* pdstp, int requester)
{
    LPFRCSTATE* node = (LPFRCSTATE*)pstate;
    float* input = (float*)psrcp;
    float* output = (float*)pdstp;
    int i;
    LPFRC* filter;
    if (node->sfn.pfnnext) {
        int result = node->sfn.pfnnext->filterfn(node->sfn.pfnnext, outputframes, output, input, node->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    filter = &node->lpf;
    for (i = 0; i < outputframes; i++) {
        float value = filter->accumulator * filter->leakage + filter->inverse * input[i];
        filter->accumulator = value;
        output[i] = value;
    }
    return outputframes;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_createLPFRC__FP10LPFRCSTATE);
#ifdef SKIP_ASM
int SFILTER_createLPFRC(LPFRCSTATE* pls)
{
    pls->sfn.pfnnext = 0;
    pls->sfn.filterfn = SFILTER_lpfRC;
    pls->sfn.pfnnext2 = 0;
    pls->sfn.pfnprev1 = 0;
    pls->sfn.pfnprev2 = 0;
    pls->sfn.clean = 0;
    pls->sfn.restorefn = 0;
    *(int*)&pls->lpf.accumulator = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_modifyLPFRC__FP10LPFRCSTATEPi);
#ifdef SKIP_ASM
void SFILTER_modifyLPFRC(LPFRCSTATE* pls, int* pparams)
{
    float ratio = (float)pparams[0] * 2.0f / (float)pparams[1];
    float rest = 1.0f - ratio;
    pls->lpf.inverse = ratio;
    pls->lpf.leakage = rest;
    pls->lpf.inverse = ratio * ((float)pparams[2] * (1.0f / 256.0f));
    pls->lpf.leakage = rest * ((float)pparams[2] * (1.0f / 256.0f));
}
#endif
