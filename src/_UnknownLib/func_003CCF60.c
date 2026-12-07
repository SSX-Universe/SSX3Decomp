#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCF60", func_003CCF60);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x8];
    int Unknown08;
    int Unknown0C;
    char Unknown10[0x90];
    int UnknownA0;
} tUnknown003CCF60;

int func_003CCF60(tUnknown003CCF60* object, int value1, int value2, int value3)
{
    if (value1 == 0) {
        return -1;
    }
    if (object->Unknown08 != 0) {
        return -1;
    }
    object->Unknown08 = value3;
    object->Unknown0C = value2;
    object->UnknownA0 = value1;
    return 0;
}
#endif
