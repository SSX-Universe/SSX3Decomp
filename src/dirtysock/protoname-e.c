#include "common.h"
#include "dirtysock/rpc-e.h"

// DirtySock's host name lookup (protoname-e; function names from Burnout 3's DirtySock symbols).

typedef struct HostentT HostentT;
struct HostentT {
    int done;
    unsigned int addr;
    int (*Done)(HostentT* host);
    void (*Free)(HostentT* host);
};

// The lookup record behind a HostentT.
typedef struct SocketLookupT {
    HostentT Host;
    char pad10[0x48];
    int iRef; // 0x58: the IOP side's lookup
} SocketLookupT;

// The unit's .bss, in retail's order.
#ifdef SKIP_ASM
static RpcCallT _ProtoName_DoneCall; // _SocketLookupDone's binding (descriptive name)
static RpcCallT _ProtoName_FreeCall; // _SocketLookupFree's binding (descriptive name)
static RpcCallT _ProtoName_LookupCall; // _SocketLookup's binding (descriptive name)
#endif
int _SocketLookupDone(HostentT* pHost);
void _SocketLookupFree(HostentT* pHost);
void* RpcAlloc(int size);
void* memset(void* dest, int c, unsigned int n);
void NetFree(void* ptr);

HostentT* _SocketLookup(const char* pName, int iTimeout);

INCLUDE_ASM("dirtysock/protoname-e", _SocketLookupDone);
#ifdef SKIP_ASM
// The HostentT Done call: asks the IOP whether the lookup has finished and, once it has, for the address.
int _SocketLookupDone(HostentT* pHost)
{
    SocketLookupT* pLookup = (SocketLookupT*)pHost;
    int iRef = pLookup->iRef;

    RpcBind(&_ProtoName_DoneCall, 'name', 'done');
    RpcCall(&_ProtoName_DoneCall, 1, iRef, 0, 0, 0, 0, 0, 1, &pLookup->Host.done);
    if (pLookup->Host.done > 0) {
        RpcBind(&_ProtoName_DoneCall, 'name', 'addr');
        RpcCall(&_ProtoName_DoneCall, 1, iRef, 0, 0, 0, 0, 0, 1, (int*)&pLookup->Host.addr);
    }
    return pLookup->Host.done;
}
#endif

INCLUDE_ASM("dirtysock/protoname-e", _SocketLookupFree);
#ifdef SKIP_ASM
void _SocketLookupFree(HostentT* pHost)
{
    SocketLookupT* pLookup = (SocketLookupT*)pHost;
    int iRef = pLookup->iRef;

    RpcBind(&_ProtoName_FreeCall, 'name', 'free');
    RpcCall(&_ProtoName_FreeCall, 1, iRef, 0, 0, 0, 0, 0, 0, 0);
    NetFree(pLookup);
}
#endif

INCLUDE_ASM("dirtysock/protoname-e", _SocketLookup);
#ifdef SKIP_ASM
// Starts looking pName up on the IOP; returns the record to poll, or 0 when out of memory.
HostentT* _SocketLookup(const char* pName, int iTimeout)
{
    SocketLookupT* pLookup = (SocketLookupT*)RpcAlloc(sizeof(SocketLookupT));

    if (pLookup != 0) {
        memset(pLookup, 0, sizeof(SocketLookupT));
        pLookup->Host.Done = _SocketLookupDone;
        pLookup->Host.Free = _SocketLookupFree;
        RpcBind(&_ProtoName_LookupCall, 'name', 'look');
        RpcCall(&_ProtoName_LookupCall, 1, 0, iTimeout, (int)pName, -1, 0, 0, 1, &pLookup->iRef);
    }
    return &pLookup->Host;
}
#endif

INCLUDE_ASM("dirtysock/protoname-e", ProtoNameAsync);
#ifdef SKIP_ASM
HostentT* ProtoNameAsync(const char* pName, int iTimeout)
{
    return _SocketLookup(pName, iTimeout);
}
#endif

INCLUDE_ASM("dirtysock/protoname-e", ProtoNameSync);
#ifdef SKIP_ASM
// Looks the name up and waits for the answer; returns the address, or 0.
unsigned int ProtoNameSync(const char* pName, int iTimeout)
{
    HostentT* pHost = _SocketLookup(pName, iTimeout);
    unsigned int uAddr = 0;

    if (pHost != 0) {
        while (pHost->Done(pHost) == 0) {
        }
        uAddr = pHost->addr;
        pHost->Free(pHost);
    }
    return uAddr;
}
#endif

