#include "common.h"
#include "netgameutil.h"

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call with up to six arguments and stores the result.
void func_003F4C98(void* call, int module, int command);
void func_003F4C68(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                   int* result);

INCLUDE_ASM("netgame/netgameutil", NetGameUtilCreate);
#ifdef SKIP_ASM
NetGameUtilRefT* NetGameUtilCreate(void)
{
    char call[0x10];
    int result;

    func_003F4C98(call, 'gmut', 'crea');
    func_003F4C68(call, 1, 0, 0, 0, 0, 0, 0, 1, &result);
    return (NetGameUtilRefT*)result;
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilDestroy);
#ifdef SKIP_ASM
void NetGameUtilDestroy(NetGameUtilRefT* ref)
{
    char call[0x10];

    func_003F4C98(call, 'gmut', 'dest');
    func_003F4C68(call, 1, (int)ref, 0, 0, 0, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", func_003E6ED8);
#ifdef SKIP_ASM
// The 'rset' command (DirtySock's NetGameUtilReset by its tag; no symbol source names it yet).
void func_003E6ED8(NetGameUtilRefT* ref)
{
    char call[0x10];

    func_003F4C98(call, 'gmut', 'rset');
    func_003F4C68(call, 1, (int)ref, 0, 0, 0, 0, 0, 1, 0);
}
#endif

INCLUDE_ASM("netgame/netgameutil", NetGameUtilConnect);
#ifdef SKIP_ASM
int NetGameUtilConnect(NetGameUtilRefT* ref, int flags, const char* address)
{
    char call[0x10];
    int result;

    func_003F4C98(call, 'gmut', 'conn');
    func_003F4C68(call, 1, (int)ref, flags, (int)address, -1, 0, 0, 1, &result);
    return result;
}
#endif
