#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6AB0", IopRpcShutdown);
#ifdef SKIP_ASM
extern unsigned char _IopRpc_bUp; // whether the RPC is up (see IopRpcCall)

// Marks the RPC as down.
void IopRpcShutdown(void)
{
    _IopRpc_bUp = 0;
}
#endif
