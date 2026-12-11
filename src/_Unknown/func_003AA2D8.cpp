#include "common.h"

INCLUDE_ASM("_Unknown/func_003AA2D8", InitInvalidHandle);
#ifdef SKIP_ASM
// Sets the third word to -1 and returns the pointer.
extern "C" unsigned int* InitInvalidHandle(unsigned int* p)
{
    p[2] = 0xFFFFFFFF;
    return p;
}
#endif
