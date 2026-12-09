#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003AF2F8", func_003AF2F8);
#ifdef SKIP_ASM
struct tUnknown003AF2F8 {
    int Unknown00;
    int Unknown04;
};

// Returns the object's second word (a getter; the class is unknown).
extern "C" int func_003AF2F8(tUnknown003AF2F8* self)
{
    return self->Unknown04;
}
#endif
