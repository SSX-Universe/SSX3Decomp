#include "common.h"
#include "dirtysock.h"
#include "online/voipman.h"

INCLUDE_ASM("_Unknown/func_00266F38", voipGetStatus__FPv);
#ifdef SKIP_ASM
int voipGetStatus(void* voip)
{
    return IopRpcGetStatus();
}
#endif
