#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6C10", IopRpcVoipSetLevel);
#ifdef SKIP_ASM
int IopRpcCall(int command, int arg1, int arg2, void* buffer, int size);
extern char _IopRpc_RecvData[];

void IopRpcVoipSetLevel(int value1, int value2)
{
    IopRpcCall(6, value1, value2, _IopRpc_RecvData, 0x80);
}
#endif
