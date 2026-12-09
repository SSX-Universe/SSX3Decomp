#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2308", func_002D2308__FPPUcPCf);
#ifdef SKIP_ASM
// Writes sixteen floats (a 4x4 matrix) and returns the bytes written.
int func_002D2308(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 16; i++) {
        func_002D21D0(pp, values[i]);
    }
    return 64;
}
#endif
