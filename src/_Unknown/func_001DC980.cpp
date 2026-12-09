#include "common.h"

INCLUDE_ASM("_Unknown/func_001DC980", func_001DC980);
#ifdef SKIP_ASM
// Copies the word at +0x10 to +0x14.
extern "C" void func_001DC980(char* self)
{
    *reinterpret_cast<int*>(self + 0x14) = *reinterpret_cast<int*>(self + 0x10);
}
#endif
