#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF6F8", func_003CF6F8);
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
    short Unknown24;
    short Unknown26;
} tUnknown003CF6F8;

int func_003CF5D0();
void func_003CF6D0();

int func_003CF6F8(tUnknown003CF6F8* object)
{
    object->Unknown04 = func_003CF6D0;
    object->Unknown00 = func_003CF5D0;
    object->Unknown08 = 0;
    object->Unknown0C = 0;
    object->Unknown10 = 0;
    object->Unknown14 = 0;
    object->Unknown1B = 0;
    object->Unknown20 = 0;
    object->Unknown1C = 0;
    object->Unknown24 = 0;
    object->Unknown26 = 1;
    return 0;
}
#endif
