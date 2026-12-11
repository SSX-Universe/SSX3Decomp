#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD690", filter);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x114];
    char Unknown114[0x30];
    char Unknown144[0x540];
    int Unknown684[1];
} tUnknown003CD690;

void reftolpc(void* source, float* result);
void lpcsynthesis(void* output, float* values, void* state, int* history);

void filter(tUnknown003CD690* object, int index, void* output)
{
    float values[12];
    reftolpc(object->Unknown114, values);
    lpcsynthesis(output, values, object->Unknown144, &object->Unknown684[index]);
}
#endif
