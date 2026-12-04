#include "common.h"
#include "dirtysock.h"

INCLUDE_ASM("dirtysock/dirtylibps2", NetTick);
#ifdef SKIP_ASM
unsigned int NetTick()
{
    return RpcElapsed();
}
#endif

INCLUDE_ASM("dirtysock/dirtylibps2", NetCompare);
