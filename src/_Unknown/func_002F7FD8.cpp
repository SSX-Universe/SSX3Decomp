#include "common.h"

INCLUDE_ASM("_Unknown/func_002F7FD8", func_002F7FD8);
#ifdef SKIP_ASM
// Returns the word at +0x44 of its argument (a member getter; the class is not known).
extern "C" int func_002F7FD8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x44);
}
#endif
