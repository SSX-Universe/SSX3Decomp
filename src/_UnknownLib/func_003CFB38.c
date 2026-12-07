#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CFB38", func_003CFB38);
#ifdef SKIP_ASM
int func_003CFB98(int value1, int value2);

int func_003CFB38(int value1, int value2)
{
    return func_003CFB98(value1, value2 / 16) * 16;
}
#endif
