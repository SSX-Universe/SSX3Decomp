#include "common.h"

INCLUDE_ASM("_Unknown/func_001DCCB0", func_001DCCB0);
#ifdef SKIP_ASM
// Stores its second argument at +0xc of the first (a member setter; the class is not known).
extern "C" void func_001DCCB0(char* self, int value)
{
    *reinterpret_cast<int*>(self + 0xc) = value;
}
#endif
