#include "common.h"

INCLUDE_ASM("_Unknown/func_002D39E8", func_002D39E8);
#ifdef SKIP_ASM
// Returns the word at +0x54 of its argument (a member getter; the class is not known).
extern "C" int func_002D39E8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x54);
}
#endif
