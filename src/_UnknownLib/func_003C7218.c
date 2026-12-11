#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7218", SNDI_initsampleattr);
#ifdef SKIP_ASM
typedef struct {
    short Unknown00;
    char Unknown02;
    char Unknown03;
    char Unknown04;
    char Unknown05;
    char Unknown06;
    char Unknown07;
    short Unknown08;
    char Unknown0A[2];
    short Unknown0C[6];
    int Unknown18[6];
    char Unknown30[0x18];
    int Unknown48[4];
    int Unknown58[4];
} tUnknown003C7218;

int SNDI_initsampleattr(tUnknown003C7218* object)
{
    int i;
    object->Unknown03 = 0x7F;
    object->Unknown04 = 0x40;
    object->Unknown08 = 8;
    object->Unknown02 = 0;
    object->Unknown00 = 0;
    object->Unknown05 = 0;
    object->Unknown06 = 0;
    object->Unknown07 = 0;
    for (i = 0; i < 4; i++) {
        object->Unknown48[i] = 0;
        object->Unknown58[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        object->Unknown0C[i] = 0;
        object->Unknown18[i] = 0;
    }
    return 0;
}
#endif
