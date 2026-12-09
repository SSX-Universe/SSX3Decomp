#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6C40", func_003F6C40);
#ifdef SKIP_ASM
extern int* D_004A5B18; // the uncached address of the RPC's receive buffer (see func_003F6A40)

// Returns the first word of the RPC's buffer.
int func_003F6C40(void)
{
    return *D_004A5B18;
}
#endif
