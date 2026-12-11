#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D2628", get_t4Vector);
#ifdef SKIP_ASM
// Reads four floats from the stream into values; returns the bytes read (unnamed).
extern "C" int get_t4Vector(char** stream, float* values)
{
    int size = 0;
    for (int i = 0; i < 4; i++) {
        size += get_float(stream, values[i]);
    }
    return size;
}
#endif
