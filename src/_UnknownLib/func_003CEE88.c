#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CEE88", func_003CEE88);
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
} tUnknown003CEE88;

int func_003CEE08();
void func_003CEB90(void* data);

int func_003CEE88(tUnknown003CEE88* object)
{
    object->Unknown00 = func_003CEE08;
    object->Unknown08 = 0;
    object->Unknown0C = 0;
    object->Unknown10 = 0;
    object->Unknown14 = 0;
    object->Unknown1B = 0;
    object->Unknown04 = 0;
    func_003CEB90(&object->Unknown20);
    return 0;
}
#endif
