#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA9D8", SFILTER_modifyHPFFIR8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x20];
    char Unknown020[0xF4];
    float Unknown114;
} tUnknown003CA9D8;

void calcFIRCoeffs(void* data, int count);

void SFILTER_modifyHPFFIR8(tUnknown003CA9D8* object, const int* values)
{
    object->Unknown114 = (float)(values[0] >> 7) / (float)(values[1] >> 8);
    calcFIRCoeffs(object->Unknown020, 3);
}
#endif
