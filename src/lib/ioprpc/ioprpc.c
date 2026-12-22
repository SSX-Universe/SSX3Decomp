// descriptive file name: the EA library's IOP RPC client for the voice module (IopRpc*, its statics _IopRpc_*),
// between lib/usbkbd/usbkbd and sharedlogin/sharedlogin. The game calls it from main/ssxapp and the voice chat code.
// C, as on main (its callers declare IopRpc* with C linkage). No other EA symbol table (Burnout 3, NFL Street 2/3
// PS2, NASCAR/FIFA/GoldenEye GC) has this library, so the file name stays descriptive.
#include "common.h"

#ifdef SKIP_ASM
#include "sifrpc.h"

// The unit's .bss (0x00526080 to 0x005261D0; the SIF buffers 64-aligned), and two commons.
static int _IopRpc_SendBuf[32] __attribute__((aligned(64)));      // the call's arguments
static struct sceSifClientData _IopRpc_Client2;                    // the bound client
static int _IopRpc_RecvData[32] __attribute__((aligned(64)));     // the call's reply
static char _IopRpc_RecvBuf[16] __attribute__((aligned(64)));     // the buffer the IOP side writes its status to
unsigned char _IopRpc_bUp;                                         // whether the RPC is up
int* _IopRpc_pRecv;                                                // its uncached address

void IopRpcCall(int number, int first, int second, void* receive, int receiveSize);
int IopRpcGetStatus(void);
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcCall);
#ifdef SKIP_ASM
// Calls the voice module's function number with two arguments, once the last call is done; waits for the reply.
void IopRpcCall(int number, int first, int second, void* receive, int receiveSize)
{
    int* send = _IopRpc_SendBuf;
    if (_IopRpc_bUp) {
        while (sceSifCheckStatRpc(&_IopRpc_Client2) > 0) {
        }
        send[0] = first;
        send[1] = second;
        while (sceSifCallRpc(&_IopRpc_Client2, number, 0, _IopRpc_SendBuf, 0x80, receive, receiveSize, 0, 0) < 0) {
        }
    }
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcInit);
#ifdef SKIP_ASM
// Binds the voice module's RPC server (0x237) and tells it where to write its status.
void IopRpcInit()
{
    _IopRpc_bUp = 1;
    func_00426B48(&_IopRpc_Client2, 0x237, 0);
    _IopRpc_pRecv = (int*)(((unsigned int)_IopRpc_RecvBuf & 0x0FFFFFFF) | 0x20000000); // the uncached address
    IopRpcCall(0, (int)_IopRpc_pRecv, 0, _IopRpc_RecvData, 0x80);
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcShutdown);
#ifdef SKIP_ASM
// Marks the RPC as down.
void IopRpcShutdown(void)
{
    _IopRpc_bUp = 0;
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipStart);
#ifdef SKIP_ASM
// Connects the voice module to a peer address, with two ports.
void IopRpcVoipStart(int value, int low, int high)
{
    IopRpcCall(2, value, (low & 0xFFFF) | (high << 16), _IopRpc_RecvData, 0x80);
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipStop);
#ifdef SKIP_ASM
void IopRpcVoipStop()
{
    IopRpcCall(3, 0, 0, _IopRpc_RecvData, 0x80);
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipStartSession);
#ifdef SKIP_ASM
void IopRpcVoipStartSession()
{
    IopRpcCall(4, 0, 0, _IopRpc_RecvData, 0x80);
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipStopSession);
#ifdef SKIP_ASM
void IopRpcVoipStopSession()
{
    IopRpcCall(5, 0, 0, _IopRpc_RecvData, 0x80);
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipIsActive);
#ifdef SKIP_ASM
int IopRpcVoipIsActive(void)
{
    return IopRpcGetStatus() & 1;
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipGetLevel);
#ifdef SKIP_ASM
void IopRpcVoipGetLevel(int* first, int* second)
{
    IopRpcCall(7, 0, 0, _IopRpc_RecvData, 0x80);
    *first = _IopRpc_RecvData[0];
    *second = _IopRpc_RecvData[1];
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcVoipSetLevel);
#ifdef SKIP_ASM
void IopRpcVoipSetLevel(int value1, int value2)
{
    IopRpcCall(6, value1, value2, _IopRpc_RecvData, 0x80);
}
#endif

INCLUDE_ASM("lib/ioprpc/ioprpc", IopRpcGetStatus);
#ifdef SKIP_ASM
// Returns the first word of the status the IOP side writes (see IopRpcInit).
int IopRpcGetStatus(void)
{
    return *_IopRpc_pRecv;
}
#endif
