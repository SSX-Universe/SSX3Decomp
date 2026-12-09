#include "common.h"
#include "online/voipman.h"

extern "C" void func_003F6C10(int level, int unknown);

INCLUDE_ASM("_Unknown/func_00266F58", func_00266F58__FPvii);
#ifdef SKIP_ASM
void func_00266F58(void* voip, int level, int unknown)
{
    if (*static_cast<int*>(voip) != 0)
        func_003F6C10(level, unknown);
    D_004A33F8 = level;
}
#endif
