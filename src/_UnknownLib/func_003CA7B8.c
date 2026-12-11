#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("_UnknownLib/func_003CA7B8", SFILTER_lpfRC);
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
