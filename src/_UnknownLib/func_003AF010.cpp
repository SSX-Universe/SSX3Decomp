#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003AF010", InitArray__FPi);
#ifdef SKIP_ASM
void* InitArray(int* p)
{
    p[0] = 0;
    p[1] = 0;
    return p;
}
#endif
