#include "common.h"

// DirtySock's host name lookup (protoname-e; function names from Burnout 3's DirtySock symbols).

typedef struct HostentT HostentT;
struct HostentT {
    int done;
    unsigned int addr;
    int (*Done)(HostentT* host);
    void (*Free)(HostentT* host);
};

HostentT* _SocketLookup(const char* pName, int iTimeout);

INCLUDE_ASM("dirtysock/protoname-e", _SocketLookupDone);

INCLUDE_ASM("dirtysock/protoname-e", _SocketLookupFree);

INCLUDE_ASM("dirtysock/protoname-e", _SocketLookup);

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

