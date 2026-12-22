#include "common.h"
#include "dirtysock.h"
#include "netconn.h"

// DirtySock rpc helpers (unplaced, see docs/notes/dirtysock_names.md): the first fills a call header with the
// module and command tags, the second makes the call (sync 1 waits; 5 also passes a buffer and its size).
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int sync, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6,
                   void* arg7);
int RpcAliveEE(void);
void RpcStartEE(int arg);
void RpcSync(void);

extern int _NetConn_bStarted; // gp+0x1AB0: set once NetConnStartup has run
extern int _NetConn_pRef; // gp+0x1AB4: the IOP side's ref
char _NetConn_strMac[24] = { 0 }; // descriptive name: the MAC string NetConnMAC builds once: '$' and 12 hex digits

INCLUDE_ASM("dirtysock/netconnps2", NetConnStartup);
#ifdef SKIP_ASM
int NetConnStartup(const char* params)
{
    char call[0x10];

    if (_NetConn_bStarted != 0) {
        return -1;
    }
    if (RpcAliveEE() <= 0) {
        RpcStartEE(0);
        RpcSync();
    }
    RpcBind(call, 'netw', 'crea');
    RpcCall(call, 1, 0, '1731', (int)params, -1, 0, 0, 1, &_NetConn_pRef);
    _NetConn_bStarted = 1;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnQuery);
#ifdef SKIP_ASM
int NetConnQuery(const char* device, NetConfigRecT* list, int size)
{
    char call[0x10];
    int result;

    RpcBind(call, 'netw', 'list');
    RpcCall(call, 5, _NetConn_pRef, 0, (int)device, -1, (int)list, size << 8, 1, &result);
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
    RpcBind(call, 'netw', 'star');
    RpcCall(call, 1, _NetConn_pRef, 0, (int)config, -1, 0, 0, 1, &result);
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
        return _NetConn_bStarted;
    }
    if (kind == 'onln') {
        RpcBind(call, 'netw', 'stat');
        RpcCall(call, 1, _NetConn_pRef, 'host', 0, 0, 0, 0, 1, &result);
        return result != 0;
    }
    if (kind == 'conn') {
        RpcBind(call, 'netw', 'stat');
        RpcCall(call, 5, _NetConn_pRef, 'conn', 0, 0, data, (int)buf, 1, &result);
        return result;
    }
    if (kind == 'host') {
        RpcBind(call, 'netw', 'stat');
        RpcCall(call, 1, _NetConn_pRef, 'host', 0, 0, 0, 0, 1, &value);
        return value;
    }
    if (kind == 'addr') {
        RpcBind(call, 'netw', 'stat');
        RpcCall(call, 1, _NetConn_pRef, 'addr', 0, 0, 0, 0, 1, &value);
        return value;
    }
    if (kind == 'macx') {
        RpcBind(call, 'netw', 'stat');
        RpcCall(call, 5, _NetConn_pRef, 'macx', 0, 0, data, (int)buf, 1, 0);
        return 0;
    }
    if (kind == 'bbnd' || kind == 'type') {
        RpcBind(call, 'netw', 'stat');
        RpcCall(call, 1, _NetConn_pRef, 'type', 0, 0, data, (int)buf, 1, &result);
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
    // Exactly the 16 digits, no terminator: retail's next .rodata string follows directly. Descriptive name.
    static const char hexDigits[16] = "0123456789abcdef";
    unsigned char mac[0x10];
    char* str = _NetConn_strMac;

    if (_NetConn_strMac[0] == 0) {
        NetConnStatus('macx', (int)mac, (void*)0x10);
        _NetConn_strMac[0] = '$';
        str[1] = hexDigits[mac[0] >> 4];
        str[2] = hexDigits[mac[0] & 0xF];
        str[3] = hexDigits[mac[1] >> 4];
        str[4] = hexDigits[mac[1] & 0xF];
        str[5] = hexDigits[mac[2] >> 4];
        str[6] = hexDigits[mac[2] & 0xF];
        str[7] = hexDigits[mac[3] >> 4];
        str[8] = hexDigits[mac[3] & 0xF];
        str[9] = hexDigits[mac[4] >> 4];
        str[10] = hexDigits[mac[4] & 0xF];
        str[11] = hexDigits[mac[5] >> 4];
        str[12] = hexDigits[mac[5] & 0xF];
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

    RpcBind(call, 'netw', 'shut');
    RpcCall(call, 1, _NetConn_pRef, 0, 0, 0, 0, 0, 1, 0);
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnShutdown);
#ifdef SKIP_ASM
int NetConnShutdown(void)
{
    char call[0x10];

    if (_NetConn_bStarted == 0) {
        return -1;
    }
    NetConnDisconnect();
    RpcBind(call, 'netw', 'dest');
    RpcCall(call, 1, _NetConn_pRef, 0, 0, 0, 0, 0, 1, 0);
    _NetConn_bStarted = 0;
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

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int _NetConn_bStarted = 0;
int _NetConn_pRef = 0;
#endif
