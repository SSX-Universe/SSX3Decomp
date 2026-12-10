#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D2790", get_char__FPPcRc);
#ifdef SKIP_ASM
int get_char(char** stream, char& value)
{
    value = **stream;
    (*stream)++;
    return 1;
}
#endif
