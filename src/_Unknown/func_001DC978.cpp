#include "common.h"

INCLUDE_ASM("_Unknown/func_001DC978", func_001DC978);
#ifdef SKIP_ASM
// Returns the word at +0x20 of its argument (a member getter; the class is not known).
extern "C" int func_001DC978(char* self)
{
    return *reinterpret_cast<int*>(self + 0x20);
}
#endif
