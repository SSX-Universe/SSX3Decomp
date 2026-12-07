#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC20", func_003CBC20);
#ifdef SKIP_ASM
extern unsigned char D_0044E770[][6][6];

// A table lookup with 1-based indices.
int func_003CBC20(int first, int second, int third)
{
    return D_0044E770[first - 1][second - 1][third - 1];
}
#endif
