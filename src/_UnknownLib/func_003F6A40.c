#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6A40", IopRpcInit);
#ifdef SKIP_ASM
void IopRpcCall(int command, int arg1, int arg2, void* buffer, int size);
int func_00426B48(void* client, int number, int mode);

extern char _IopRpc_Client2[];
extern char _IopRpc_RecvData[];
extern char _IopRpc_RecvBuf[];
extern char _IopRpc_bUp;
extern unsigned int _IopRpc_pRecv;

void IopRpcInit()
{
    _IopRpc_bUp = 1;
    func_00426B48(_IopRpc_Client2, 0x237, 0);
    _IopRpc_pRecv = ((unsigned int)_IopRpc_RecvBuf & 0x0FFFFFFF) | 0x20000000; // the uncached address
    IopRpcCall(0, _IopRpc_pRecv, 0, _IopRpc_RecvData, 0x80);
}
#endif
