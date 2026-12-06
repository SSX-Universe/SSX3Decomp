#include "common.h"
#include "render/bxps2tex.h"
#include "render/ps2scratchpad.h"

INCLUDE_ASM("_Unknown/func_0038F708", func_0038F708__FPvii);
#ifdef SKIP_ASM
void* func_0038F708(void* ptr, int size, int mode)
{
    func_00371D10(ptr, D_004A5B84, size >> 4, mode);
    return D_004A5B84;
}
#endif
