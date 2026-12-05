#include "common.h"
#include "dirtysock.h"
#include "netconn.h"

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call (sync 1 waits; 5 also passes a buffer and its size).
int func_003F4C98(void* call, int module, int command);
int func_003F4C68(void* call, int sync, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6,
                   void* arg7);
int RpcAliveEE(void);
void RpcStartEE(int arg);
void RpcSync(void);

extern int D_004A4BA0; // gp+0x1AB0: set once NetConnStartup has run
extern int D_004A4BA4; // gp+0x1AB4: the IOP side's ref
extern char D_004512E8[]; // the MAC string NetConnMAC builds once: '$' and 12 hex digits
extern const char D_00497028[]; // hex digits

INCLUDE_ASM("dirtysock/netconnps2", NetConnStartup);
#ifdef SKIP_ASM
int NetConnStartup(const char* params)
{
    char call[0x10];

    if (D_004A4BA0 != 0) {
        return -1;
    }
    if (RpcAliveEE() <= 0) {
        RpcStartEE(0);
        RpcSync();
    }
    func_003F4C98(call, 'netw', 'crea');
    func_003F4C68(call, 1, 0, '1731', (int)params, -1, 0, 0, 1, &D_004A4BA4);
    D_004A4BA0 = 1;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnQuery);
#ifdef SKIP_ASM
int NetConnQuery(const char* device, NetConfigRecT* list, int size)
{
    char call[0x10];
    int result;

    func_003F4C98(call, 'netw', 'list');
    func_003F4C68(call, 5, D_004A4BA4, 0, (int)device, -1, (int)list, size << 8, 1, &result);
    return result;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnConnect);
#ifdef SKIP_ASM
// param is an option string that this version only defaults; nothing reads it afterwards.
int NetConnConnect(const NetConfigRecT* config, const char* param)
{
    char call[0x10];
    int result;

    if (param == 0) {
        param = "";
    }
    func_003F4C98(call, 'netw', 'star');
    func_003F4C68(call, 1, D_004A4BA4, 0, (int)config, -1, 0, 0, 1, &result);
    return result;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnStatus);
#ifdef SKIP_ASM
int NetConnStatus(int kind, int data, void* buf)
{
    char call[0x10];
    int result;
    int value;

    if (kind == 'open') {
        return D_004A4BA0;
    }
    if (kind == 'onln') {
        func_003F4C98(call, 'netw', 'stat');
        func_003F4C68(call, 1, D_004A4BA4, 'host', 0, 0, 0, 0, 1, &result);
        return result != 0;
    }
    if (kind == 'conn') {
        func_003F4C98(call, 'netw', 'stat');
        func_003F4C68(call, 5, D_004A4BA4, 'conn', 0, 0, data, (int)buf, 1, &result);
        return result;
    }
    if (kind == 'host') {
        func_003F4C98(call, 'netw', 'stat');
        func_003F4C68(call, 1, D_004A4BA4, 'host', 0, 0, 0, 0, 1, &value);
        return value;
    }
    if (kind == 'addr') {
        func_003F4C98(call, 'netw', 'stat');
        func_003F4C68(call, 1, D_004A4BA4, 'addr', 0, 0, 0, 0, 1, &value);
        return value;
    }
    if (kind == 'macx') {
        func_003F4C98(call, 'netw', 'stat');
        func_003F4C68(call, 5, D_004A4BA4, 'macx', 0, 0, data, (int)buf, 1, 0);
        return 0;
    }
    if (kind == 'bbnd' || kind == 'type') {
        func_003F4C98(call, 'netw', 'stat');
        func_003F4C68(call, 1, D_004A4BA4, 'type', 0, 0, data, (int)buf, 1, &result);
        if (kind == 'bbnd') {
            result = (result >> 2) & 1;
        }
        return result;
    }
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnMAC);
#ifdef SKIP_ASM
char* NetConnMAC(void)
{
    unsigned char mac[0x10];
    char* str = D_004512E8;

    if (D_004512E8[0] == 0) {
        NetConnStatus('macx', (int)mac, (void*)0x10);
        D_004512E8[0] = '$';
        str[1] = D_00497028[mac[0] >> 4];
        str[2] = D_00497028[mac[0] & 0xF];
        str[3] = D_00497028[mac[1] >> 4];
        str[4] = D_00497028[mac[1] & 0xF];
        str[5] = D_00497028[mac[2] >> 4];
        str[6] = D_00497028[mac[2] & 0xF];
        str[7] = D_00497028[mac[3] >> 4];
        str[8] = D_00497028[mac[3] & 0xF];
        str[9] = D_00497028[mac[4] >> 4];
        str[10] = D_00497028[mac[4] & 0xF];
        str[11] = D_00497028[mac[5] >> 4];
        str[12] = D_00497028[mac[5] & 0xF];
        str[13] = 0;
    }
    return str;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnDisconnect);
#ifdef SKIP_ASM
int NetConnDisconnect(void)
{
    char call[0x10];

    func_003F4C98(call, 'netw', 'shut');
    func_003F4C68(call, 1, D_004A4BA4, 0, 0, 0, 0, 0, 1, 0);
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnShutdown);
#ifdef SKIP_ASM
int NetConnShutdown(void)
{
    char call[0x10];

    if (D_004A4BA0 == 0) {
        return -1;
    }
    NetConnDisconnect();
    func_003F4C98(call, 'netw', 'dest');
    func_003F4C68(call, 1, D_004A4BA4, 0, 0, 0, 0, 0, 1, 0);
    D_004A4BA0 = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnElapsed);
#ifdef SKIP_ASM
// Milliseconds since startup.
unsigned int NetConnElapsed(void)
{
    return RpcElapsed();
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnSleep);
#ifdef SKIP_ASM
void NetConnSleep(int ms)
{
    unsigned int end;

    if (ms == 0) {
        ms = 5;
    }
    if (ms > 0) {
        end = RpcElapsed() + ms;
        while (RpcElapsed() < end) {
            RpcElapsed();
        }
    }
}
#endif
