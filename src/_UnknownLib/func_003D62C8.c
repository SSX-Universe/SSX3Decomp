#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D62C8", func_003D62C8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[4];
    signed char Unknown04;
    char Unknown05[9];
    signed char Unknown0E;
    char Unknown0F[0x25];
    signed char Unknown34;
    char Unknown35[0x1F];
    int Unknown54;
} tUnknown003D62C8;

void func_002AF6C0(int id, int value);

void func_003D62C8(tUnknown003D62C8* object, signed char percent)
{
    object->Unknown04 = percent;
    if (object->Unknown0E < 0) {
        func_002AF6C0(object->Unknown54, object->Unknown34 * percent / 100);
    }
}
#endif
