#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBB28", SFILTER_rsfinit);
#ifdef SKIP_ASM
typedef struct {
    void* Unknown00;
    int Unknown04;
    char Unknown08[0x18];
    int Unknown20;
    short Unknown24;
    short Unknown26;
    int Unknown28[4];
} tUnknownObject;

void SFILTER_rsf(void);

void SFILTER_rsfinit(tUnknownObject* object)
{
    int i;
    object->Unknown00 = SFILTER_rsf;
    object->Unknown04 = 0;
    object->Unknown20 = 0;
    object->Unknown24 = 0;
    object->Unknown26 = 0;
    for (i = 3; i >= 0; i--) {
        object->Unknown28[i] = 0;
    }
}
#endif
