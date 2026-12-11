#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D26F8", get_tQuaternion);
#ifdef SKIP_ASM
// Reads a quaternion, w first, from a comm stream (unnamed). Returns the bytes read.
extern "C" int get_tQuaternion(char** stream, tQuaternion& value)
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
