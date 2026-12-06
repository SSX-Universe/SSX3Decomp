#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D2790", func_002D2790__FPPcRc);
#ifdef SKIP_ASM
int func_002D2790(char** stream, char& value)
{
    value = **stream;
    (*stream)++;
    return 1;
}
#endif
