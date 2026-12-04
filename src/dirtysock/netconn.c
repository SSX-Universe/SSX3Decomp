#include "common.h"

INCLUDE_ASM("dirtysock/netconn", NetConnIdleAdd);
#ifdef SKIP_ASM
// Idle callbacks: up to 16 functions with their references.
typedef struct NetConnIdleT {
    void (*func)(void* ref);
    void* ref;
} NetConnIdleT;

static NetConnIdleT _NetConn_Idle[16];

int NetConnIdleAdd(void (*func)(void* ref), void* ref)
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
int NetConnIdleDel(void (*func)(void* ref), void* ref)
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
