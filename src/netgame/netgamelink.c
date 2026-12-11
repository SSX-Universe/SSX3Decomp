#include "common.h"

#include "string.h"
#include "netgamelink.h"
#include "dirtysock.h"

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call (synchronously when sync is 1).
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int sync, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6,
                   void* arg7);
int RpcPeek(void* buffer, int* size);
void NetFree(void* ptr);

// The call headers, one per command.
extern int sLinkDestroyState[];
extern int sLinkStatusState[];
extern int sLinkRecvState[];
extern int sLinkSendState[];

INCLUDE_ASM("netgame/netgamelink", NetGameLinkDestroy);
#ifdef SKIP_ASM
void NetGameLinkDestroy(NetGameLinkRefT* link)
{
    RpcBind(sLinkDestroyState, 'gmlk', 'dest');
    RpcCall(sLinkDestroyState, 0, link->handle, 0, 0, 0, 0, 0, 1, 0);
    NetFree(link);
}
#endif

INCLUDE_ASM("netgame/netgamelink", _NetGameLinkStatusCallback);
#ifdef SKIP_ASM
// The 'stat' call's completion: copies the status the IOP wrote. The link comes in as the ninth argument.
int _NetGameLinkStatusCallback(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  NetGameLinkRefT* link)
{
    link->status = *(NetGameLinkStatusT*)UNCACHED(link->statusBuf);
    link->statusBusy = 0;
    return 0;
}
#endif

INCLUDE_ASM("netgame/netgamelink", NetGameLinkStatus);
#ifdef SKIP_ASM
// Asks the IOP for the link status (waiting for it when statusBusy is -1) and returns the last copy.
NetGameLinkStatusT* NetGameLinkStatus(NetGameLinkRefT* link)
{
    int sync = 0;

    if (link->statusBusy == -1) {
        link->statusBusy = 0;
        sync = 1;
    }
    if (link->statusBusy == 0) {
        link->statusBusy = 1;
        RpcBind(sLinkStatusState, 'gmlk', 'stat');
        if (!sync) {
            RpcCall(sLinkStatusState, 0, link->handle, 0, 0, 0, (int)link->statusBuf, 0x150, (int)_NetGameLinkStatusCallback,
                          link);
        } else {
            RpcCall(sLinkStatusState, 1, link->handle, 0, 0, 0, (int)link->statusBuf, 0x150, 1, 0);
            _NetGameLinkStatusCallback(0, 0, 0, 0, 0, 0, 0, 0, link);
        }
    }
    return &link->status;
}
#endif

INCLUDE_ASM("netgame/netgamelink", NetGameLinkPeek);
#ifdef SKIP_ASM
// Copies the next packet of the receive buffer into *packet (NULL when there is none); returns the bytes left.
int NetGameLinkPeek(NetGameLinkRefT* link, NetGamePacketT** packet)
{
    if (packet != 0) {
        if (link->recvPos < link->recvLen) {
            (*packet)->head = *(NetGamePacketHeadT*)UNCACHED(link->recvBuf + link->recvPos);
            memcpy(*packet, UNCACHED(link->recvBuf + link->recvPos), (*packet)->head.len);
        } else {
            *packet = 0;
        }
    }
    return link->recvLen - link->recvPos;
}
#endif

INCLUDE_ASM("netgame/netgamelink", NetGameLinkRecv);
#ifdef SKIP_ASM
int NetGameLinkRecv(NetGameLinkRefT* link, void* packet, int len)
{
    int size;
    int result = 0;

    if (link->recvLen < 0) {
        int id = RpcPeek(link->recvBuf, &size);

        if (id >= 0 && id != link->recvId) {
            link->recvPos = 0x10;
            link->recvId = id;
            link->recvLen = size + 0x10;
        }
    }
    if (link->recvPos < link->recvLen) {
        if (len == 1) {
            NetGameLinkPeek(link, (NetGamePacketT**)&packet);
            result = ((NetGamePacketT*)packet)->head.len;
            link->recvPos += result;
        } else if (len >= link->recvLen - link->recvPos) {
            result = link->recvLen - link->recvPos;
            memcpy(packet, UNCACHED(link->recvBuf + link->recvPos), result);
            link->recvPos = link->recvLen;
        }
    }
    if (link->recvPos == link->recvLen) {
        link->recvPos = 0;
        link->recvLen = -1;
        link->recvTime = RpcElapsed();
        RpcBind(sLinkRecvState, 'gmlk', 'recv');
        RpcCall(sLinkRecvState, 1, link->handle, (int)link->recvBuf, 0, 0, 0, 0, 0, 0);
    }
    return result;
}
#endif

INCLUDE_ASM("netgame/netgamelink", NetGameLinkSend);
#ifdef SKIP_ASM
int NetGameLinkSend(NetGameLinkRefT* link, void* packet, int len)
{
    int sent;

    if (len == 1) {
        len = (((NetGamePacketT*)packet)->head.size + 0x14 + 3) & 0x7FFC;
        ((NetGamePacketT*)packet)->head.len = len;
    }
    memcpy(&sent, UNCACHED(link->sendAck), sizeof(sent));
    if (link->sendSize - (link->sendPos - sent) < len) {
        return 0;
    }
    link->sendPos += len;
    RpcBind(sLinkSendState, 'gmlk', 'send');
    RpcCall(sLinkSendState, 1, link->handle, 0, (int)packet, len, 0, 0, 0, 0);
    return 1;
}
#endif
