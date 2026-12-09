#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2248", func_002D2248__FPPUcPCf);
#ifdef SKIP_ASM
int func_002D2248(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 3; i++) {
        func_002D21D0(pp, values[i]);
    }
    return 12;
}
#endif
