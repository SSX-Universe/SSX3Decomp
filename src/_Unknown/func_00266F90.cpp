#include "common.h"
#include "online/voipman.h"

extern "C" void func_003F6BA0(int* first, int* second);

INCLUDE_ASM("_Unknown/func_00266F90", func_00266F90__FPvPiT1);
#ifdef SKIP_ASM
void func_00266F90(void* voip, int* level, int* unknown)
{
    if (*static_cast<int*>(voip) != 0)
        func_003F6BA0(level, unknown);
}
#endif
