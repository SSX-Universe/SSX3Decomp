#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D22A8", writeVector4__FPPUcPCf);
#ifdef SKIP_ASM
int writeVector4(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 4; i++) {
        writeFloat(pp, values[i]);
    }
    return 16;
}
#endif
