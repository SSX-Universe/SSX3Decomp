#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D22A8", func_002D22A8__FPPUcPCf);
#ifdef SKIP_ASM
int func_002D22A8(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 4; i++) {
        func_002D21D0(pp, values[i]);
    }
    return 16;
}
#endif
