#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CEED0", func_003CEED0);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x20];
    char Unknown020[0xF8];
    float Unknown118;
} tUnknown003CEED0;

void func_003CE7C0(void* data, int count);

void func_003CEED0(tUnknown003CEED0* object, const int* values)
{
    object->Unknown118 = (float)(values[0] >> 8) * 2.0f / (float)(values[1] >> 8);
    func_003CE7C0(object->Unknown020, 2);
}
#endif
