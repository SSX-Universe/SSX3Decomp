#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B13A8", func_003B13A8);
#ifdef SKIP_ASM
unsigned int func_003B1258(int bits);
void func_003B1340();

unsigned int func_003B13A8()
{
    unsigned int value = func_003B1258(32);
    func_003B1340();
    return value;
}
#endif
