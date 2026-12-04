#include "common.h"
#include "dirtysock.h"

INCLUDE_ASM("dirtysock/netconnps2", NetConnStartup);

INCLUDE_ASM("dirtysock/netconnps2", NetConnQuery);

INCLUDE_ASM("dirtysock/netconnps2", NetConnConnect);

INCLUDE_ASM("dirtysock/netconnps2", NetConnStatus);

INCLUDE_ASM("dirtysock/netconnps2", NetConnMAC);

INCLUDE_ASM("dirtysock/netconnps2", NetConnDisconnect);

INCLUDE_ASM("dirtysock/netconnps2", NetConnShutdown);

INCLUDE_ASM("dirtysock/netconnps2", NetConnElapsed);
#ifdef SKIP_ASM
// Milliseconds since startup.
unsigned int NetConnElapsed(void)
{
    return RpcElapsed();
}
#endif

INCLUDE_ASM("dirtysock/netconnps2", NetConnSleep);
