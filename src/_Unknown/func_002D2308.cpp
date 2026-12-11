#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2308", writeMatrix__FPPUcPCf);
#ifdef SKIP_ASM
// Writes sixteen floats (a 4x4 matrix) and returns the bytes written.
int writeMatrix(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 16; i++) {
        writeFloat(pp, values[i]);
    }
    return 64;
}
#endif
