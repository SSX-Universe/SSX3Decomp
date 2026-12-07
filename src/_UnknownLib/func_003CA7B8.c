#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA7B8", func_003CA7B8);
#ifdef SKIP_ASM
typedef struct tUnknown003CA7B8Source {
    int (*Unknown00)(struct tUnknown003CA7B8Source* source, int count, float* output, float* input, int channel);
} tUnknown003CA7B8Source;

typedef struct {
    float Unknown00;
    float Unknown04;
    float Unknown08;
} tUnknown003CA7B8Filter;

typedef struct {
    char Unknown00[8];
    tUnknown003CA7B8Source* Unknown08;
    char Unknown0C[0xE];
    unsigned char Unknown1A;
    char Unknown1B;
    tUnknown003CA7B8Filter Unknown1C;
} tUnknown003CA7B8;

int func_003CA7B8(tUnknown003CA7B8* node, int count, float* input, float* output)
{
    int i;
    tUnknown003CA7B8Filter* filter;
    if (node->Unknown08) {
        int result = node->Unknown08->Unknown00(node->Unknown08, count, output, input, node->Unknown1A);
        if (result <= 0) {
            return result;
        }
    }
    filter = &node->Unknown1C;
    for (i = 0; i < count; i++) {
        float value = filter->Unknown00 * filter->Unknown04 + filter->Unknown08 * input[i];
        filter->Unknown00 = value;
        output[i] = value;
    }
    return count;
}
#endif
