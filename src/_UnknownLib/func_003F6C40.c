#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6C40", IopRpcGetStatus);
#ifdef SKIP_ASM
extern int* _IopRpc_pRecv; // the uncached address of the RPC's receive buffer (see IopRpcInit)

// Returns the first word of the RPC's buffer.
int IopRpcGetStatus(void)
{
    return *_IopRpc_pRecv;
}
#endif
