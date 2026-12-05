#include "common.h"
#include "dirtysock.h"
#include "netconn.h"

INCLUDE_ASM("dirtysock/netconn", NetConnIdleAdd);
#ifdef SKIP_ASM
// Idle callbacks: up to 16 functions with their references.
typedef struct NetConnIdleT {
    void (*func)(void* ref, unsigned int tick);
    void* ref;
} NetConnIdleT;

static NetConnIdleT _NetConn_Idle[16];

int NetConnIdleAdd(void (*func)(void* ref, unsigned int tick), void* ref)
{
    int i;
    NetConnIdleT* idle = _NetConn_Idle;
    for (i = 0; i < 16; i++, idle++) {
        if (idle->func == 0) {
            idle->func = func;
            idle->ref = ref;
            return 0;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/netconn", NetConnIdleDel);
#ifdef SKIP_ASM
int NetConnIdleDel(void (*func)(void* ref, unsigned int tick), void* ref)
{
    int i;
    NetConnIdleT* idle = _NetConn_Idle;
    for (i = 0; i < 16; i++, idle++) {
        if (idle->func == func && idle->ref == ref) {
            idle->func = 0;
            idle->ref = 0;
            return 0;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/netconn", NetConnIdle);
#ifdef SKIP_ASM
extern int D_004A4BA0;          // gp+0x1AB0: set once NetConnStartup (netconnps2) has run
extern unsigned int D_004A4BAC; // gp+0x1ABC: when the rpc layer may next run
void func_003F4A78(void);       // the rpc layer update (unplaced, see docs/notes/dirtysock_names.md)

void NetConnIdle(void)
{
    int i;
    NetConnIdleT* idle;

    if (D_004A4BA0 != 0) {
        if (RpcElapsed() < D_004A4BAC) {
            return;
        }
        D_004A4BAC = RpcElapsed() + 5;
    }
    func_003F4A78();
    for (i = 15, idle = _NetConn_Idle; i >= 0; i--, idle++) {
        if (idle->func != 0) {
            idle->func(idle->ref, RpcElapsed());
        }
    }
}
#endif
