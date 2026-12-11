#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA8A0", SFILTER_modifyLPFRC);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x20];
    float Unknown20;
    float Unknown24;
} tUnknown003CA8A0;

void SFILTER_modifyLPFRC(tUnknown003CA8A0* object, const int* values)
{
    float ratio = (float)values[0] * 2.0f / (float)values[1];
    float rest = 1.0f - ratio;
    object->Unknown24 = ratio;
    object->Unknown20 = rest;
    object->Unknown24 = ratio * ((float)values[2] * (1.0f / 256.0f));
    object->Unknown20 = rest * ((float)values[2] * (1.0f / 256.0f));
}
#endif
