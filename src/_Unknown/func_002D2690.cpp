#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D2690", func_002D2690);
#ifdef SKIP_ASM
// Reads sixteen floats from the stream into values (a matrix); returns the bytes read (unnamed).
extern "C" int func_002D2690(char** stream, float* values)
{
    int size = 0;
    for (int i = 0; i < 16; i++) {
        size += get_float(stream, values[i]);
    }
    return size;
}
#endif
