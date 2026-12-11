#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D63F8", PATHI_customsfxfade);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x10];
    int Unknown10;
    char Unknown14;
    char Unknown15;
    char Unknown16;
    char Unknown17[0x3D];
    int Unknown54;
} tUnknown003D63F8;

extern int milliseconds[];
int pathxSND_getfxlevel(int id);

void PATHI_customsfxfade(tUnknown003D63F8* object, int value1, int value2)
{
    int result;
    object->Unknown10 = milliseconds[0];
    object->Unknown15 = value2;
    result = pathxSND_getfxlevel(object->Unknown54);
    object->Unknown16 = value1;
    object->Unknown14 = result;
}
#endif
