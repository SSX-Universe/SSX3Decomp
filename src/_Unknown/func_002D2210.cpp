#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2210", func_002D2210__FPPUcUi);
#ifdef SKIP_ASM
int func_002D2210(unsigned char** pp, unsigned int value)
{
    unsigned char* p = *pp;
    p[0] = value;
    p[1] = value >> 8;
    p[2] = value >> 16;
    p[3] = value >> 24;
    *pp += 4;
    return 4;
}
#endif
