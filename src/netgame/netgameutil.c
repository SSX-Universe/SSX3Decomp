#include "common.h"
#include "netgameutil.h"

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call with up to six arguments and stores the result.
int sprintf(char* buffer, const char* format, ...);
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

INCLUDE_ASM("netgame/netgameutil", NetGameUtilComplete);
#ifdef SKIP_ASM

// Sends the 'gmut' module's 'comp' command and returns its result: the comm ref once the connection is up.
void* NetGameUtilComplete(NetGameUtilRefT* ref)
{
    int call[4];
    int result;
    RpcBind(call, 'gmut', 'comp');
    RpcCall(call, 1, (int)ref, 0, 0, 0, 0, 0, 1, &result);
    return (void*)result;
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilStatus);
#ifdef SKIP_ASM

// Sends the 'gmut' module's 'stat' command with two values and returns its result.
int NetGameUtilStatus(int value, int value2)
{
    int call[4];
    int result;
    RpcBind(call, 'gmut', 'stat');
    RpcCall(call, 1, value, value2, 0, 0, 0, 0, 1, &result);
    return result;
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilTable);
#ifdef SKIP_ASM

// Sends the 'gmut' module's 'stat' command with one value.
void NetGameUtilTable(int value)
{
    int call[4];
    RpcBind(call, 'gmut', 'stat');
    RpcCall(call, 1, value, 0, 0, 0, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilAdvert);
#ifdef SKIP_ASM
extern const char D_004A4860[];

// Formats the kind and name and sends the text with the 'gmut' module's 'advt' command.
void NetGameUtilAdvert(NetGameUtilRefT* ref, const char* kind, const char* name)
{
    char text[0x100];
    int call[4];
    sprintf(text, D_004A4860, kind, name);
    RpcBind(call, 'gmut', 'advt');
    RpcCall(call, 1, (int)ref, 0, (int)text, -1, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilWithdraw);
#ifdef SKIP_ASM

// Sends the 'gmut' module's 'with' command with one value.
void NetGameUtilWithdraw(int value)
{
    int call[4];
    RpcBind(call, 'gmut', 'with');
    RpcCall(call, 1, value, 0, 0, 0, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilLocate);
#ifdef SKIP_ASM

extern const char D_004A4868[]; // the default text

// Sends the 'gmut' module's 'loca' command with the name (the default text when null; kind isn't sent) and returns
// its result.
unsigned int NetGameUtilLocate(NetGameUtilRefT* ref, const char* kind, const char* name)
{
    int call[4];
    int result;
    if (name == 0) {
        name = D_004A4868;
    }
    RpcBind(call, 'gmut', 'loca');
    RpcCall(call, 1, (int)ref, 0, (int)name, -1, 0, 0, 1, &result);
    return result;
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilQuery);
#ifdef SKIP_ASM

extern const char D_004A4868[]; // the default text

// Sends the 'gmut' module's 'quer' command and returns its result.
int NetGameUtilQuery(int value, const char* text, int arg2, int arg3)
{
    int call[4];
    int result;
    if (text == 0) {
        text = D_004A4868;
    }
    RpcBind(call, 'gmut', 'quer');
    RpcCall(call, 5, value, 0, (int)text, -1, arg2, arg3, 1, &result);
    return result;
}
#endif
