#include "common.h"
#include "vector.h"
#include "_Unknown/tUnknownVu0Patch.h"

INCLUDE_ASM("_Unknown/func_00391480", func_00391480__16tUnknownVu0PatchP8t4Vector);
#ifdef SKIP_ASM
// Copies 0x640 bytes of VU0 data memory (mapped at 0x11004200) to dest.
void tUnknownVu0Patch::func_00391480(t4Vector* dest)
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
