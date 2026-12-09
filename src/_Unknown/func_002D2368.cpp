#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2368", func_002D2368__FPPUcPCf);
#ifdef SKIP_ASM
// Writes four floats, the last one first (a quaternion's w before x, y, z?).
int func_002D2368(unsigned char** pp, const float* values)
{
    func_002D21D0(pp, values[3]);
    func_002D21D0(pp, values[0]);
    func_002D21D0(pp, values[1]);
    func_002D21D0(pp, values[2]);
    return 16;
}
#endif
