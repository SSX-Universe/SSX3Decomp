#include "common.h"

INCLUDE_ASM("_Unknown/func_001411A0", func_001411A0);
#ifdef SKIP_ASM
// Returns the word at +0x44 of its argument (a member getter; the class is not known).
extern "C" int func_001411A0(char* self)
{
    return *reinterpret_cast<int*>(self + 0x44);
}
#endif
