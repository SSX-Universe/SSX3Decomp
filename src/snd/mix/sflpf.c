#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/sflpf", SFILTER_lpfRC);
#ifdef SKIP_ASM
int SFILTER_lpfRC(LPFRCSTATE* node, int count, float* input, float* output)
{
    int i;
    LPFRC* filter;
    if (node->sfn.pfnnext) {
        int result = node->sfn.pfnnext->filterfn(node->sfn.pfnnext, count, output, input, node->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    filter = &node->lpf;
    for (i = 0; i < count; i++) {
        float value = filter->accumulator * filter->leakage + filter->inverse * input[i];
        filter->accumulator = value;
        output[i] = value;
    }
    return count;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_createLPFRC);
#ifdef SKIP_ASM
int SFILTER_createLPFRC(LPFRCSTATE* pls)
{
    pls->sfn.pfnnext = 0;
    pls->sfn.filterfn = (SFILTERFN)SFILTER_lpfRC;
    pls->sfn.pfnnext2 = 0;
    pls->sfn.pfnprev1 = 0;
    pls->sfn.pfnprev2 = 0;
    pls->sfn.clean = 0;
    pls->sfn.restorefn = 0;
    *(int*)&pls->lpf.accumulator = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_modifyLPFRC);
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
