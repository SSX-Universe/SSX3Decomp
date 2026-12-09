#include "common.h"

INCLUDE_ASM("_Unknown/func_002F7FC0", func_002F7FC0);
#ifdef SKIP_ASM
// Returns the word at +0xa0 of its argument (a member getter; the class is not known).
extern "C" int func_002F7FC0(char* self)
{
    return *reinterpret_cast<int*>(self + 0xa0);
}
#endif
