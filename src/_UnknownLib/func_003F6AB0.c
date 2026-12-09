#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6AB0", func_003F6AB0);
#ifdef SKIP_ASM
extern unsigned char D_004A5B14; // whether the RPC is up (see func_003F6960)

// Marks the RPC as down.
void func_003F6AB0(void)
{
    D_004A5B14 = 0;
}
#endif
