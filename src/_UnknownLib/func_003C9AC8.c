#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9AC8", SFILTER_unpackfinit);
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
} tUnknown003C9AC8Object;

typedef struct {
    int Unknown00;
    char Unknown04[0x8];
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
    char Unknown1C[0xC];
    void (*Unknown28)();
} tUnknown003C9AC8Source;

int SFILTER_unpackf();
void SFILTER_unpackfgetframe();

void SFILTER_unpackfinit(tUnknown003C9AC8Object* object, tUnknown003C9AC8Source* source)
{
    object->Unknown00 = SFILTER_unpackf;
    object->Unknown1C = source->Unknown00;
    object->Unknown20 = 0;
    object->Unknown24 = source->Unknown0C;
    object->Unknown28 = source->Unknown18;
    source->Unknown28 = SFILTER_unpackfgetframe;
    object->Unknown04 = 0;
}
#endif
