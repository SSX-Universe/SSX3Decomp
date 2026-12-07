#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B2318", func_003B2318);
#ifdef SKIP_ASM
int func_003B1270();
void func_003B1290(int bits);

// Skips bytes while func_003B1270 is nonzero; returns how many.
int func_003B2318()
{
    int count = 0;
    while (func_003B1270()) {
        func_003B1290(8);
        count++;
    }
    return count;
}
#endif
