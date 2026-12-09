#include "common.h"

INCLUDE_ASM("_Unknown/func_001E02C8", func_001E02C8);
#ifdef SKIP_ASM
// Returns the word at +0x4c of its argument (a member getter; the class is not known).
extern "C" int func_001E02C8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x4c);
}
#endif
