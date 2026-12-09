#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D21D0", func_002D21D0__FPPUcf);
#ifdef SKIP_ASM
int func_002D21D0(unsigned char** pp, float value)
{
    unsigned int bits = *(unsigned int*)&value;
    unsigned char* p = *pp;
    p[0] = bits;
    p[1] = bits >> 8;
    p[2] = bits >> 16;
    p[3] = bits >> 24;
    *pp += 4;
    return 4;
}
#endif
