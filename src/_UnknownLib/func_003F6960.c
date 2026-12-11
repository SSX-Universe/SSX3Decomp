#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6960", IopRpcCall);
#ifdef SKIP_ASM
extern unsigned char _IopRpc_bUp;
extern int _IopRpc_SendBuf[];
extern char _IopRpc_Client2[];

int sceSifCheckStatRpc(void* client);
int sceSifCallRpc(void* client, int number, int mode, void* send, int sendSize, int receive, int receiveSize,
                  void* endFunction, void* endParameter);

void IopRpcCall(int number, int first, int second, int receive, int receiveSize)
{
    int* send = _IopRpc_SendBuf;
    if (_IopRpc_bUp) {
        while (sceSifCheckStatRpc(_IopRpc_Client2) > 0) {
        }
        send[0] = first;
        send[1] = second;
        while (sceSifCallRpc(_IopRpc_Client2, number, 0, _IopRpc_SendBuf, 0x80, receive, receiveSize, 0, 0) < 0) {
        }
    }
}
#endif
