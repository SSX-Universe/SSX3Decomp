#include "common.h"

INCLUDE_ASM("_Unknown/func_00361D48", func_00361D48);
#ifdef SKIP_ASM
// Returns the word at +0x10 of its argument (a member getter; the class is not known).
extern "C" int func_00361D48(char* self)
{
    return *reinterpret_cast<int*>(self + 0x10);
}
#endif
