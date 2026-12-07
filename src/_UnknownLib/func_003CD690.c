#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD690", func_003CD690);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x114];
    char Unknown114[0x30];
    char Unknown144[0x540];
    int Unknown684[1];
} tUnknown003CD690;

void func_003CD590(void* source, float* result);
void func_003CE410(void* output, float* values, void* state, int* history);

void func_003CD690(tUnknown003CD690* object, int index, void* output)
{
    float values[12];
    func_003CD590(object->Unknown114, values);
    func_003CE410(output, values, object->Unknown144, &object->Unknown684[index]);
}
#endif
