#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6BA0", IopRpcVoipGetLevel);
#ifdef SKIP_ASM
void IopRpcCall(int command, int arg1, int arg2, void* buffer, int size);

extern int _IopRpc_RecvData[];

void IopRpcVoipGetLevel(int* first, int* second)
{
    IopRpcCall(7, 0, 0, _IopRpc_RecvData, 0x80);
    *first = _IopRpc_RecvData[0];
    *second = _IopRpc_RecvData[1];
}
#endif
