#include "common.h"
#include "online/voipman.h"

extern "C" void IopRpcVoipSetLevel(int level, int unknown);

INCLUDE_ASM("_Unknown/func_00266F58", voipSetLevel__FPvii);
#ifdef SKIP_ASM
void voipSetLevel(void* voip, int level, int unknown)
{
    if (*static_cast<int*>(voip) != 0)
        IopRpcVoipSetLevel(level, unknown);
    gVoipLevel = level;
}
#endif
