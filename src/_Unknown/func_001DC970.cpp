#include "common.h"

INCLUDE_ASM("_Unknown/func_001DC970", func_001DC970);
#ifdef SKIP_ASM
// Returns the word at +0x18 of its argument (a member getter; the class is not known).
extern "C" int func_001DC970(char* self)
{
    return *reinterpret_cast<int*>(self + 0x18);
}
#endif
