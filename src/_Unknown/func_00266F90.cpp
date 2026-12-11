#include "common.h"
#include "online/voipman.h"

extern "C" void IopRpcVoipGetLevel(int* first, int* second);

INCLUDE_ASM("_Unknown/func_00266F90", voipGetLevel__FPvPiT1);
#ifdef SKIP_ASM
void voipGetLevel(void* voip, int* level, int* unknown)
{
    if (*static_cast<int*>(voip) != 0)
        IopRpcVoipGetLevel(level, unknown);
}
#endif
