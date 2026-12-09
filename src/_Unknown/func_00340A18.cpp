#include "common.h"

INCLUDE_ASM("_Unknown/func_00340A18", func_00340A18);
#ifdef SKIP_ASM
// Twice the float at +0x70, or -1 when the word at +0 is zero.
extern "C" float func_00340A18(char* self)
{
    if (*reinterpret_cast<int*>(self) == 0)
        return -1.0f;
    return *reinterpret_cast<float*>(self + 0x70) * 2.0f;
}
#endif
