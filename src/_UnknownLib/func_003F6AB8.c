#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6AB8", IopRpcVoipStart);
#ifdef SKIP_ASM
int IopRpcCall(int command, int arg1, int arg2, void* buffer, int size);
extern char _IopRpc_RecvData[];

void IopRpcVoipStart(int value, int low, int high)
{
    IopRpcCall(2, value, (low & 0xFFFF) | (high << 16), _IopRpc_RecvData, 0x80);
}
#endif
