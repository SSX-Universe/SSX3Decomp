#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5D88", ProtoAriesTick);
#ifdef SKIP_ASM
unsigned int RpcElapsed(); // milliseconds since start

int ProtoAriesTick(void* ref)
{
    return RpcElapsed();
}
#endif
