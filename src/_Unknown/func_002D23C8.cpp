#include "common.h"

INCLUDE_ASM("_Unknown/func_002D23C8", put_char__FPPcc);
#ifdef SKIP_ASM
// Writes one byte at a moving cursor and advances it; returns 1.
int put_char(char** cursor, char c)
{
    **cursor = c;
    (*cursor)++;
    return 1;
}
#endif
