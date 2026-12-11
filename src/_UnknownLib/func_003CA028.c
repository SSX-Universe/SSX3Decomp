#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA028", SFILTER_unpackxafinit);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    char Unknown04[8];
    int Unknown0C;
    char Unknown10[0x18];
    void (*Unknown28)();
} tUnknown003CA028Source;

typedef struct {
    void (*Unknown00)();
    void (*Unknown04)();
    char Unknown08[0x14];
    void* Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
} tUnknown003CA028;

void SFILTER_unpackxaf();
void SFILTER_unpackgetframexaf();
void SFILTER_unpackxafrestore();
int __nw__Q23Snd12CEAXABLKDecfUi(int size);
void* __Q23Snd12CEAXABLKDecf(int handle);
void Feed__Q23Snd12CEAXABLKDecfPvii(void* object, int arg1, int size, int count);

void SFILTER_unpackxafinit(tUnknown003CA028* object, tUnknown003CA028Source* source)
{
    object->Unknown00 = SFILTER_unpackxaf;
    object->Unknown04 = SFILTER_unpackxafrestore;
    object->Unknown20 = source->Unknown00;
    object->Unknown24 = source->Unknown0C;
    object->Unknown28 = 0;
    object->Unknown1C = __Q23Snd12CEAXABLKDecf(__nw__Q23Snd12CEAXABLKDecfUi(0xA8));
    source->Unknown28 = SFILTER_unpackgetframexaf;
    Feed__Q23Snd12CEAXABLKDecfPvii(object->Unknown1C, object->Unknown20, object->Unknown24 * 4, object->Unknown24);
}
#endif
