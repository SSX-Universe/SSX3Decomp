#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF498", SFILTER_twopoleinit);
#ifdef SKIP_ASM
typedef struct {
    int (*Unknown00)();
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    char Unknown18[3];
    char Unknown1B;
    char Unknown1C[0x18];
    int Unknown34;
    int Unknown38;
    int Unknown3C;
} tUnknown003CF498;

int SFILTER_twopole();

int SFILTER_twopoleinit(tUnknown003CF498* object)
{
    object->Unknown08 = 0;
    object->Unknown00 = SFILTER_twopole;
    object->Unknown0C = 0;
    object->Unknown10 = 0;
    object->Unknown14 = 0;
    object->Unknown1B = 0;
    object->Unknown04 = 0;
    object->Unknown34 = 0;
    object->Unknown38 = 0;
    object->Unknown3C = 0;
    return 0;
}
#endif
