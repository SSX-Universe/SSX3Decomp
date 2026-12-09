#include "common.h"

INCLUDE_ASM("_Unknown/func_0036A1B0", func_0036A1B0);
#ifdef SKIP_ASM
// Clears the first word, sets the second to -1 and returns -1.
extern "C" int func_0036A1B0(int unused, int* p)
{
    p[0] = 0;
    p[1] = -1;
    return -1;
}
#endif
