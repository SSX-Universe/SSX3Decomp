#include "common.h"

INCLUDE_ASM("_Unknown/func_002D23C8", func_002D23C8__FPPcc);
#ifdef SKIP_ASM
// Writes one byte at a moving cursor and advances it; returns 1.
int func_002D23C8(char** cursor, char c)
{
    **cursor = c;
    (*cursor)++;
    return 1;
}
#endif
