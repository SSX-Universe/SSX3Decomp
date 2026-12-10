#include "common.h"
#include "online/voipman.h"

extern "C" void func_003F6C10(int level, int unknown);

INCLUDE_ASM("_Unknown/func_00266F58", voipSetLevel__FPvii);
#ifdef SKIP_ASM
void voipSetLevel(void* voip, int level, int unknown)
{
    if (*static_cast<int*>(voip) != 0)
        func_003F6C10(level, unknown);
    gVoipLevel = level;
}
#endif
