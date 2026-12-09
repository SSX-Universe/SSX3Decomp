#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD138", func_003CD138);
#ifdef SKIP_ASM
struct tUnknownFloatPair {
    float Unknown0;
    float Unknown4;
};

struct tUnknownCdObject {
    char Unknown00[0x98];
    float Unknown98;
    float Unknown9C;
};

// Gives back the two floats at 0x98 and 0x9C as a pair.
extern "C" tUnknownFloatPair func_003CD138(tUnknownCdObject* self)
{
    tUnknownFloatPair result;
    result.Unknown0 = self->Unknown98;
    result.Unknown4 = self->Unknown9C;
    return result;
}
#endif
