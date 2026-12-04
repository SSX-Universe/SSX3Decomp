#include "common.h"
#include "dirtysock/protoaries.h"

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesCreate);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesDestroy);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesListen);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesUnlisten);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesStatus);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesUpdate);
#ifdef SKIP_ASM
void ProtoAriesUpdate(void)
{
}
#endif

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesSend);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesRecvCB);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesPeek);

INCLUDE_ASM("dirtysock/protoaries-e", ProtoAriesRecv);
