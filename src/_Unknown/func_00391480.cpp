#include "common.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_00391480", func_00391480);
#ifdef SKIP_ASM
// Copies 0x640 bytes of VU1 data memory starting at 0x11004200 to dest (unnamed).
extern "C" void func_00391480(int unused, t4Vector* dest)
{
    const t4Vector* src = reinterpret_cast<const t4Vector*>(0x11004200);
    for (int i = 9; i >= 0; i--) {
        dest[0] = src[0];
        dest[1] = src[1];
        dest[2] = src[2];
        dest[3] = src[3];
        dest[4] = src[4];
        dest[5] = src[5];
        dest[6] = src[6];
        dest[7] = src[7];
        dest[8] = src[8];
        dest[9] = src[9];
        src += 10;
        dest += 10;
    }
}
#endif
