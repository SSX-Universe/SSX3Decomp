#include "common.h"
#include "netgameutil.h"

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call with up to six arguments and stores the result.
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                   int* result);

INCLUDE_ASM("netgame/netgameutil", NetGameUtilCreate);
#ifdef SKIP_ASM
NetGameUtilRefT* NetGameUtilCreate(void)
{
    char call[0x10];
    int result;

    RpcBind(call, 'gmut', 'crea');
    RpcCall(call, 1, 0, 0, 0, 0, 0, 0, 1, &result);
    return (NetGameUtilRefT*)result;
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilDestroy);
#ifdef SKIP_ASM
void NetGameUtilDestroy(NetGameUtilRefT* ref)
{
    char call[0x10];

    RpcBind(call, 'gmut', 'dest');
    RpcCall(call, 1, (int)ref, 0, 0, 0, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilReset);
#ifdef SKIP_ASM
// The 'rset' command (named from the PSP map, netgameutil.o).
void NetGameUtilReset(NetGameUtilRefT* ref)
{
    char call[0x10];

    RpcBind(call, 'gmut', 'rset');
    RpcCall(call, 1, (int)ref, 0, 0, 0, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilConnect);
#ifdef SKIP_ASM
int NetGameUtilConnect(NetGameUtilRefT* ref, int flags, const char* address)
{
    char call[0x10];
    int result;

    RpcBind(call, 'gmut', 'conn');
    RpcCall(call, 1, (int)ref, flags, (int)address, -1, 0, 0, 1, &result);
    return result;
}
#endif
