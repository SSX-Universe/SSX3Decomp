#include "common.h"

#include "string.h"
#include "netgamelink.h"
#include "dirtysock.h"

// DirtySock rpc helpers, declared the same way in netgame/netgamelink.
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int sync, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6,
            void* arg7);
void RpcBuffer(void* buffer, int length);
void* RpcAlloc(int size); // realmem.h declares it too, but that header is C++ only

INCLUDE_ASM("_UnknownLib/func_003E66F0", NetGameLinkCreate);
#ifdef SKIP_ASM
// Makes the EE side of a game link: one block holds the ref, the 64-byte aligned status, receive and ack buffers,
// all registered with the rpc layer, then the IOP side is asked to create its half ('gmlk' 'crea'). The owner
// argument isn't used.
NetGameLinkRefT* NetGameLinkCreate(void* comm, int owner, int bufLen)
{
    char call[0x10];
    int size;
    int buf;
    NetGameLinkRefT* link;

    size = bufLen + 0x394;
    link = (NetGameLinkRefT*)RpcAlloc(size);
    memset(link, 0, size);
    // buf is advanced in place through the three 64-byte aligned buffers.
    buf = ((int)link + 0x1BF) & ~0x3F;
    link->recvBuf = (char*)buf;
    link->statusBusy = -1;
    link->unk168 = bufLen;
    buf += bufLen;
    buf += 0x3F;
    buf &= ~0x3F;
    link->sendSize = bufLen;
    link->statusBuf = (NetGameLinkStatusT*)buf;
    buf += 399;
    buf &= ~0x3F;
    link->sendAck = (int*)buf;
    RpcBuffer(link->statusBuf, 0x150);
    RpcBuffer(link->recvBuf, link->unk168);
    RpcBuffer(link->sendAck, 4);
    RpcBind(call, 'gmlk', 'crea');
    RpcCall(call, 1, (int)comm, bufLen, (int)&link->sendAck, 4, 0, 0, 1, link);
    return link;
}
#endif
