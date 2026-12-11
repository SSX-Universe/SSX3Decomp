#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA990", SFILTER_createHPFFIR8);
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
    int Unknown1C;
    int Unknown20;
} tUnknown003CA990;

int SFILTER_hpfFIR8();
void SNDI_fir8init(void* data);

int SFILTER_createHPFFIR8(tUnknown003CA990* object)
{
    object->Unknown00 = SFILTER_hpfFIR8;
    object->Unknown08 = 0;
    object->Unknown0C = 0;
    object->Unknown10 = 0;
    object->Unknown14 = 0;
    object->Unknown1B = 0;
    object->Unknown04 = 0;
    SNDI_fir8init(&object->Unknown20);
    return 0;
}
#endif
