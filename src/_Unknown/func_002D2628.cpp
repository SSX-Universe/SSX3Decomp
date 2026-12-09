#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D2628", func_002D2628);
#ifdef SKIP_ASM
// Reads four floats from the stream into values; returns the bytes read (unnamed).
extern "C" int func_002D2628(char** stream, float* values)
{
    int size = 0;
    for (int i = 0; i < 4; i++) {
        size += get_float(stream, values[i]);
    }
    return size;
}
#endif
