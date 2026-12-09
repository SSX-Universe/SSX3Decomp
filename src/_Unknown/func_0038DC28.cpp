#include "common.h"

INCLUDE_ASM("_Unknown/func_0038DC28", func_0038DC28__FPUi);
#ifdef SKIP_ASM
// Sets four words to -1 (an unnamed 16-byte record's reset).
void func_0038DC28(unsigned int* words)
{
    words[0] = 0xFFFFFFFF;
    words[1] = 0xFFFFFFFF;
    words[2] = 0xFFFFFFFF;
    words[3] = 0xFFFFFFFF;
}
#endif
