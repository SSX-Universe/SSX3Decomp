#include "common.h"

INCLUDE_ASM("_Unknown/func_001411B0", func_001411B0);
#ifdef SKIP_ASM
// Returns the word at +0x0 of its argument (a member getter; the class is not known).
extern "C" int func_001411B0(char* self)
{
    return *reinterpret_cast<int*>(self + 0x0);
}
#endif
