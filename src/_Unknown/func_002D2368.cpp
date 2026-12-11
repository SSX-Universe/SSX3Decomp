#include "common.h"
#include "serialwrite.h"

INCLUDE_ASM("_Unknown/func_002D2368", writeQuaternion__FPPUcPCf);
#ifdef SKIP_ASM
// Writes four floats, the last one first (a quaternion's w before x, y, z?).
int writeQuaternion(unsigned char** pp, const float* values)
{
    writeFloat(pp, values[3]);
    writeFloat(pp, values[0]);
    writeFloat(pp, values[1]);
    writeFloat(pp, values[2]);
    return 16;
}
#endif
