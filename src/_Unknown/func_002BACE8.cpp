#include "common.h"

INCLUDE_ASM("_Unknown/func_002BACE8", func_002BACE8);
#ifdef SKIP_ASM
// Returns the word at +0x41c of its argument (a member getter; the class is not known).
extern "C" int func_002BACE8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x41c);
}
#endif
