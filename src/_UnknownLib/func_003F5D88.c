#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5D88", func_003F5D88);
#ifdef SKIP_ASM
unsigned int RpcElapsed(); // milliseconds since start

int func_003F5D88(void* ref)
{
    return RpcElapsed();
}
#endif
