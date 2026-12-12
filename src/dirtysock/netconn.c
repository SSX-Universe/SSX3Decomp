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

static NetConnIdleT _NetConn_IdleList[16];

int NetConnIdleAdd(void (*func)(void* ref, unsigned int tick), void* ref)
{
    int i;
    NetConnIdleT* idle = _NetConn_IdleList;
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
    NetConnIdleT* idle = _NetConn_IdleList;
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
extern int _NetConn_bStarted;          // gp+0x1AB0: set once NetConnStartup (netconnps2) has run
extern unsigned int _NetConn_uIdleTime; // gp+0x1ABC: when the rpc layer may next run
void RpcDone(void);       // the rpc layer update (unplaced, see docs/notes/dirtysock_names.md)

void NetConnIdle(void)
{
    int i;
    NetConnIdleT* idle;

    if (_NetConn_bStarted != 0) {
        if (RpcElapsed() < _NetConn_uIdleTime) {
            return;
        }
        _NetConn_uIdleTime = RpcElapsed() + 5;
    }
    RpcDone();
    for (i = 15, idle = _NetConn_IdleList; i >= 0; i--, idle++) {
        if (idle->func != 0) {
            idle->func(idle->ref, RpcElapsed());
        }
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int _NetConn_uIdleTime = 0;
#endif
