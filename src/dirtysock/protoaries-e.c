#include "common.h"
#include "string.h"
#include "eekernel.h"
#include "dirtysock/protoaries.h"
#include "dirtysock.h"

// The connection address block shared with the IOP (0x20 bytes, 64-byte aligned): a sockaddr for the peer
// and, after the 'stat' call, the local one at 0x10.
typedef struct ProtoAriesAddrT {
    unsigned short family; // 0x0
    unsigned short port;   // 0x2
    unsigned int addr;     // 0x4
    unsigned int zero[2];  // 0x8
    unsigned char local[0x10]; // 0x10
} ProtoAriesAddrT;

struct ProtoAriesRefT {
    int handle;           // 0x0 the IOP side's ref
    volatile ProtoAriesAddrT* sa; // 0x4
    volatile int recvBusy; // 0x8 1 while a 'recv' call is out
    volatile int recvPos;  // 0xC
    volatile int recvLen;  // 0x10
    int bufSize;          // 0x14
    char* recvBuf;        // 0x18
};

// One piece of a 'send' call: the 12-byte header, then the payload.
typedef struct ProtoAriesVecT {
    int len;
    const void* data;
} ProtoAriesVecT;

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call.
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int sync, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6,
                   void* arg7);
void* RpcAlloc(int size);
void NetFree(void* ptr);

// The call headers, one per command (the unit's .bss).
#ifdef SKIP_ASM
static int _ProtoAries_CreateCall[4]; // descriptive name
static int _ProtoAries_DestroyCall[4]; // descriptive name
static int _ProtoAries_ListenCall[4]; // descriptive name
static int _ProtoAries_UnlistenCall[4]; // descriptive name
static int _ProtoAries_StatusCall[4]; // descriptive name
static int _ProtoAries_SendCall[4]; // descriptive name
static int _ProtoAries_PeekCall[4]; // descriptive name
static int _ProtoAries_RecvCall[4]; // descriptive name
#endif
extern char D_004A4BB8[]; // "" for an empty payload

#define GET16(p) (((p)[0] << 8) | (p)[1])
#define GET32(p) ((((((p)[0] << 8) | (p)[1]) << 8 | (p)[2]) << 8) | (p)[3])
#define GET32B(p) (((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8) | (p)[3])

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesCreate);
#ifdef SKIP_ASM
ProtoAriesRefT* ProtoAriesCreate(int size)
{
    ProtoAriesRefT* ref;

    if (size < 0x1000) {
        size = 0x1000;
    }
    if (size > 0x2000) {
        size = 0x2000;
    }
    ref = (ProtoAriesRefT*)RpcAlloc(size + 0x9C);
    if (ref == 0) {
        return 0;
    }
    memset(ref, 0, 0x9C);
    ref->bufSize = size;
    ref->sa = (ProtoAriesAddrT*)(((int)ref + 0x1C + 0x3F) & ~0x3F);
    ref->recvBuf = (char*)ref->sa + 0x40;
    memset(ref->sa, 0, 0x20);
    memset(ref->recvBuf, 0, ref->bufSize);
    SyncDCache(ref->sa, (char*)ref->sa + 0x20);
    SyncDCache(ref->recvBuf, ref->recvBuf + ref->bufSize);
    FlushCache(0);
    RpcBind(_ProtoAries_CreateCall, 'sess', 'crea');
    RpcCall(_ProtoAries_CreateCall, 1, 0, size, 0, 0, 0, 0, 1, ref);
    if (ref->handle == 0) {
        NetFree(ref);
        ref = 0;
    }
    return ref;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesDestroy);
#ifdef SKIP_ASM
void ProtoAriesDestroy(ProtoAriesRefT* ref)
{
    RpcBind(_ProtoAries_DestroyCall, 'sess', 'dest');
    RpcCall(_ProtoAries_DestroyCall, 1, ref->handle, 0, 0, 0, 0, 0, 1, 0);
    NetFree(ref);
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesListen);
#ifdef SKIP_ASM
int ProtoAriesListen(ProtoAriesRefT* ref, unsigned int addr, int port)
{
    if (ref->sa->family != 0) {
        return -1;
    }
    ref->sa->family = 2;
    ref->sa->port = 0;
    ref->sa->addr = 0;
    ref->sa->zero[0] = 0;
    ref->sa->zero[1] = 0;
    ((unsigned char*)ref->sa)[2] = (unsigned char)(port >> 8);
    ((unsigned char*)ref->sa)[3] = (unsigned char)port;
    {
        unsigned int val = addr;
        ((unsigned char*)ref->sa)[7] = (unsigned char)val;
        val >>= 8;
        ((unsigned char*)ref->sa)[6] = (unsigned char)val;
        val >>= 8;
        ((unsigned char*)ref->sa)[5] = (unsigned char)val;
        val >>= 8;
        ((unsigned char*)ref->sa)[4] = (unsigned char)val;
    }
    SyncDCache(ref->sa, (char*)ref->sa + 0x20);
    RpcBind(_ProtoAries_ListenCall, 'sess', 'conn');
    RpcCall(_ProtoAries_ListenCall, 0, ref->handle, 0, (int)ref->sa, 0x10, 0, 0, 0, 0);
    ref->recvLen = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesUnlisten);
#ifdef SKIP_ASM
int ProtoAriesUnlisten(ProtoAriesRefT* ref)
{
    RpcBind(_ProtoAries_UnlistenCall, 'sess', 'disc');
    RpcCall(_ProtoAries_UnlistenCall, 0, ref->handle, 0, 0, 0, 0, 0, 0, 0);
    memset(ref->sa, 0, 0x20);
    ref->recvLen = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesStatus);
#ifdef SKIP_ASM
int ProtoAriesStatus(ProtoAriesRefT* ref, int kind)
{
    RpcBind(_ProtoAries_StatusCall, 'sess', 'stat');
    RpcCall(_ProtoAries_StatusCall, 0, ref->handle, 0, 0, 0, (int)ref->sa, 0x20, 1, 0);
    if (kind == 'port') {
        return GET16((unsigned char*)ref->sa + 2);
    }
    if (kind == 'addr') {
        return GET32((unsigned char*)ref->sa + 4);
    }
    if (kind == 'ladr') {
        return GET32((unsigned char*)ref->sa + 0x14);
    }
    if (kind == 'lprt') {
        return GET16((unsigned char*)ref->sa + 0x12);
    }
    if (kind == 'ibuf') {
        return ref->recvLen;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesUpdate);
#ifdef SKIP_ASM
void ProtoAriesUpdate(ProtoAriesRefT* ref)
{
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesSend);
#ifdef SKIP_ASM
int ProtoAriesSend(ProtoAriesRefT* ref, int kind, int tag, const char* data, int size)
{
    unsigned char head[0xC];
    ProtoAriesVecT vec[3];

    ProtoAriesUpdate(ref);
    if (size < 0) {
        size = strlen(data) + 1;
    }
    size += 0xC;
    head[8] = size >> 24;
    head[9] = size >> 16;
    head[10] = size >> 8;
    head[11] = size;
    head[0] = kind >> 24;
    head[1] = kind >> 16;
    head[2] = kind >> 8;
    head[3] = kind;
    head[4] = tag >> 24;
    head[5] = tag >> 16;
    head[6] = tag >> 8;
    head[7] = tag;
    vec[0].len = 0xC;
    vec[0].data = head;
    vec[1].len = size - 0xC;
    vec[1].data = data;
    vec[2].len = 0;
    RpcBind(_ProtoAries_SendCall, 'sess', 'send');
    RpcCall(_ProtoAries_SendCall, 2, ref->handle, 0, (int)vec, 0, 0, 0, 0, 0);
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesRecvCB);
#ifdef SKIP_ASM
int ProtoAriesRecvCB(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int len,
                     ProtoAriesRefT* ref)
{
    ref->recvLen = len;
    ref->recvPos = 0;
    ref->recvBusy = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesPeek);
#ifdef SKIP_ASM
int ProtoAriesPeek(ProtoAriesRefT* ref, int* kind, int* tag, char** data)
{
    unsigned char* packet;
    char* body;
    int len;

    if (ref->recvPos >= ref->recvLen) {
        if (ref->recvBusy == 0 && ref->recvPos >= ref->recvLen) {
            ref->recvBusy = 1;
            if (ref->recvLen > 0) {
                InvalidDCache(ref->recvBuf, ref->recvBuf + ref->bufSize - 1);
                ref->recvLen = 0;
                ref->recvPos = ref->recvLen;
            }
            RpcBind(_ProtoAries_PeekCall, 'sess', 'recv');
            RpcCall(_ProtoAries_PeekCall, 0, ref->handle, 0, 0, 0, (int)ref->recvBuf, ref->bufSize,
                          (int)ProtoAriesRecvCB, ref);
        }
        return -1;
    }
    packet = (unsigned char*)ref->recvBuf + ref->recvPos;
    body = ref->recvBuf + ref->recvPos + 0xC;
    len = GET32B(packet + 8);
    len -= 0xC;
    if (len <= 0) {
        body = D_004A4BB8;
    } else {
        body[len - 1] = 0;
    }
    if (kind != 0) {
        *kind = GET32B(packet);
    }
    if (tag != 0) {
        *tag = GET32B(packet + 4);
    }
    if (data != 0) {
        *data = body;
    }
    return len;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesRecv);
#ifdef SKIP_ASM
int ProtoAriesRecv(ProtoAriesRefT* ref, int* kind, int* tag, char* buf, int size)
{
    int len = ProtoAriesPeek(ref, kind, tag, 0);

    if (len >= 0) {
        if (len < size) {
            size = len;
        }
        if (buf != 0) {
            memcpy(buf, ref->recvBuf + ref->recvPos + 0xC, size);
        }
        ref->recvPos += len + 0xC;
        if (ref->recvPos >= ref->recvLen && ref->recvBusy == 0 && ref->recvPos >= ref->recvLen) {
            ref->recvBusy = 1;
            if (ref->recvLen > 0) {
                InvalidDCache(ref->recvBuf, ref->recvBuf + ref->bufSize - 1);
                ref->recvLen = 0;
                ref->recvPos = ref->recvLen;
            }
            RpcBind(_ProtoAries_RecvCall, 'sess', 'recv');
            RpcCall(_ProtoAries_RecvCall, 0, ref->handle, 0, 0, 0, (int)ref->recvBuf, ref->bufSize,
                          (int)ProtoAriesRecvCB, ref);
        }
    }
    return len;
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesTick);
#ifdef SKIP_ASM
int ProtoAriesTick(ProtoAriesRefT* ref)
{
    return RpcElapsed();
}
#endif
