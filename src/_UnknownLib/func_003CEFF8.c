#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CEFF8", SFILTER_modifyBPFFIR8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x20];
    char Unknown020[0xF4];
    float Unknown114;
    float Unknown118;
} tUnknown003CEFF8;

void calcFIRCoeffs(void* data, int count);

void SFILTER_modifyBPFFIR8(tUnknown003CEFF8* object, const int* values)
{
    float x = (float)(values[0] >> 7);
    float y = (float)(values[1] >> 7);
    float divisor = (float)(values[2] >> 8);
    object->Unknown114 = x / divisor;
    object->Unknown118 = y / divisor;
    calcFIRCoeffs(object->Unknown020, 4);
}
#endif
