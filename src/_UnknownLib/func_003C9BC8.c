#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9BC8", SFILTER_unpacklfinit);
#ifdef SKIP_ASM
typedef struct {
    int (*Unknown00)();
    int Unknown04;
    char Unknown08[0x14];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
} tUnknown003C9BC8Object;

typedef struct {
    int Unknown00;
    char Unknown04[0x8];
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
    char Unknown1C[0xC];
    void (*Unknown28)();
} tUnknown003C9BC8Source;

int SFILTER_unpacklf();
void SFILTER_unpacklfgetframe();

void SFILTER_unpacklfinit(tUnknown003C9BC8Object* object, tUnknown003C9BC8Source* source)
{
    object->Unknown00 = SFILTER_unpacklf;
    object->Unknown1C = source->Unknown00;
    object->Unknown20 = 0;
    object->Unknown24 = source->Unknown10;
    object->Unknown28 = source->Unknown14;
    object->Unknown2C = source->Unknown18;
    source->Unknown28 = SFILTER_unpacklfgetframe;
}
#endif
