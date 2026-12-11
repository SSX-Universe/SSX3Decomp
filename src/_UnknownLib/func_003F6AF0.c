#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6AF0", IopRpcVoipStop);
#ifdef SKIP_ASM
int IopRpcCall(int command, int arg1, int arg2, void* buffer, int size);
extern char _IopRpc_RecvData[];

void IopRpcVoipStop()
{
    IopRpcCall(3, 0, 0, _IopRpc_RecvData, 0x80);
}
#endif
