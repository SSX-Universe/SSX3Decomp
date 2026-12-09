#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D26F8", func_002D26F8);
#ifdef SKIP_ASM
// Reads a quaternion, w first, from a comm stream (unnamed). Returns the bytes read.
extern "C" int func_002D26F8(char** stream, tQuaternion& value)
{
    float w, x, y, z;
    int size = get_float(stream, w);
    size += get_float(stream, x);
    size += get_float(stream, y);
    size += get_float(stream, z);
    value = tQuaternion(w, x, y, z);
    return size;
}
#endif
