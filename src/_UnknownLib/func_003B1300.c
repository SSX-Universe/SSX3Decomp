#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1300", func_003B1300);
#ifdef SKIP_ASM
unsigned int func_003B1258(int bits);
void func_003B1290(int bits);

// Reads the next bits and moves past them.
int func_003B1300(int bits)
{
    int value = func_003B1258(bits);
    func_003B1290(bits);
    return value;
}
#endif
