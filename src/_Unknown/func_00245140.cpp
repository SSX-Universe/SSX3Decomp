#include "common.h"

INCLUDE_ASM("_Unknown/func_00245140", idleNetConn__Fv);
#ifdef SKIP_ASM
#include "network/commsystem.h"
#include "netconn.h"

// Idles the network connection while a comm system exists.
void idleNetConn()
{
    if (cCommSystem::mCommSystem) {
        NetConnIdle();
    }
}
#endif
