#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6B50", IopRpcVoipStopSession);
#ifdef SKIP_ASM
int IopRpcCall(int command, int arg1, int arg2, void* buffer, int size);
extern char _IopRpc_RecvData[];

void IopRpcVoipStopSession()
{
    IopRpcCall(5, 0, 0, _IopRpc_RecvData, 0x80);
}
#endif
