#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D6448", PATHI_customdrylevelfade);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x18];
    int Unknown18;
    char Unknown1C;
    char Unknown1D;
    char Unknown1E;
    char Unknown1F[0x35];
    int Unknown54;
} tUnknown003D6448;

extern int milliseconds[];
int pathxSND_getdrylevel(int id);

void PATHI_customdrylevelfade(tUnknown003D6448* object, int value1, int value2)
{
    int result;
    object->Unknown18 = milliseconds[0];
    object->Unknown1D = value2;
    result = pathxSND_getdrylevel(object->Unknown54);
    object->Unknown1E = value1;
    object->Unknown1C = result;
}
#endif
