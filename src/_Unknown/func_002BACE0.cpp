#include "common.h"

INCLUDE_ASM("_Unknown/func_002BACE0", func_002BACE0);
#ifdef SKIP_ASM
// Stores its second argument at +0x3f0 of the first (a member setter; the class is not known).
extern "C" void func_002BACE0(char* self, int value)
{
    *reinterpret_cast<int*>(self + 0x3f0) = value;
}
#endif
