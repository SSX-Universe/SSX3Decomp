#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2248", writeVector3__FPPUcPCf);
#ifdef SKIP_ASM
int writeVector3(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 3; i++) {
        writeFloat(pp, values[i]);
    }
    return 12;
}
#endif
