#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF2C0", SFILTER_mixerinit);
#ifdef SKIP_ASM
typedef struct {
    int (*Unknown00)();
    void (*Unknown04)();
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    char Unknown18[3];
    char Unknown1B;
    int Unknown1C;
    int Unknown20;
} tUnknown003CF2C0;

int SFILTER_mixer();
void SFILTER_mixerrestore();

int SFILTER_mixerinit(tUnknown003CF2C0* object)
{
    object->Unknown04 = SFILTER_mixerrestore;
    object->Unknown00 = SFILTER_mixer;
    object->Unknown08 = 0;
    object->Unknown0C = 0;
    object->Unknown10 = 0;
    object->Unknown14 = 0;
    object->Unknown1B = 0;
    object->Unknown1C = 0;
    object->Unknown20 = 0;
    return 0;
}
#endif
