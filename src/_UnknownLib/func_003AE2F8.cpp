#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003AE2F8", func_003AE2F8);
#ifdef SKIP_ASM
struct tUnknown003AE2F8 {
    char Unknown00[0x70];
    int Unknown70;
};

// Stores a value in the object (a setter; the class is unknown).
extern "C" void func_003AE2F8(tUnknown003AE2F8* self, int value)
{
    self->Unknown70 = value;
}
#endif
