#include "common.h"

// Declared before dirtysock.h, whose prototypes take it.
typedef struct NetGameLinkRefT NetGameLinkRefT;

#include "string.h"
#include "dirtysock.h"

// DirtySock's game link: a ref kept on the EE that talks to the IOP side through rpc calls. Fields named from use.
typedef struct NetGameLinkStatusT {
    int data[0x54];
} NetGameLinkStatusT;

typedef struct NetGamePacketHeadT {
    short len;  // the whole packet, header included, rounded up to 4
    char kind;
    unsigned char size; // the payload
} NetGamePacketHeadT;

typedef struct NetGamePacketT {
    NetGamePacketHeadT head;
} NetGamePacketT;

struct NetGameLinkRefT {
    int handle;                  // 0x0 the IOP side's ref
    int statusBusy;              // 0x4 1 while a status call is out, -1 to force a synchronous one
    NetGameLinkStatusT status;   // 0x8
    NetGameLinkStatusT* statusBuf; // 0x158 where the IOP writes the status
    int recvId;                  // 0x15C
    int recvPos;                 // 0x160
    int recvLen;                 // 0x164 -1 while waiting for a buffer
    int unk168;                  // 0x168
    char* recvBuf;               // 0x16C
    unsigned int recvTime;       // 0x170
    int sendSize;                // 0x174
    int sendPos;                 // 0x178
    int* sendAck;                // 0x17C how far the IOP has sent
};

// The uncached alias of an EE address, for buffers the IOP writes.
#define UNCACHED(p) ((void*)(((unsigned int)(p) & 0x0FFFFFFF) | 0x20000000))

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call (synchronously when sync is 1).
void func_003F4C98(void* call, int module, int command);
void func_003F4C68(void* call, int sync, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6,
                   void* arg7);
int RpcPeek(void* buffer, int* size);
void NetFree(void* ptr);

// The call headers, one per command.
extern int D_0051EE98[];
extern int D_0051EEA8[];
extern int D_0051EEB8[];
extern int D_0051EEC8[];

INCLUDE_ASM("netgame/netgamelink", NetGameLinkDestroy);
#ifdef SKIP_ASM
void NetGameLinkDestroy(NetGameLinkRefT* link)
{
    func_003F4C98(D_0051EE98, 'gmlk', 'dest');
    func_003F4C68(D_0051EE98, 0, link->handle, 0, 0, 0, 0, 0, 1, 0);
    NetFree(link);
}
#endif

INCLUDE_ASM("netgame/netgamelink", func_003E6878);
#ifdef SKIP_ASM
// The 'stat' call's completion: copies the status the IOP wrote. The link comes in as the ninth argument.
int func_003E6878(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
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
        func_003F4C98(D_0051EEA8, 'gmlk', 'stat');
        if (!sync) {
            func_003F4C68(D_0051EEA8, 0, link->handle, 0, 0, 0, (int)link->statusBuf, 0x150, (int)func_003E6878,
                          link);
        } else {
            func_003F4C68(D_0051EEA8, 1, link->handle, 0, 0, 0, (int)link->statusBuf, 0x150, 1, 0);
            func_003E6878(0, 0, 0, 0, 0, 0, 0, 0, link);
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
        func_003F4C98(D_0051EEB8, 'gmlk', 'recv');
        func_003F4C68(D_0051EEB8, 1, link->handle, (int)link->recvBuf, 0, 0, 0, 0, 0, 0);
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
    func_003F4C98(D_0051EEC8, 'gmlk', 'send');
    func_003F4C68(D_0051EEC8, 1, link->handle, 0, (int)packet, len, 0, 0, 0, 0);
    return 1;
}
#endif
