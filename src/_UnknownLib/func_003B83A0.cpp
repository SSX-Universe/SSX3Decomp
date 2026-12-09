#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B83A0", func_003B83A0);
#ifdef SKIP_ASM
extern "C" void func_003B84E0(int index, int a, int b, float* values);

// Sets a level for one index and one or more of the fields selected by bits 0x10, 0x20 and 0x40 (all of 0x1F8's
// bits if none is given) and applies it to every channel.
extern "C" int func_003B83A0(int flags, int value)
{
    int index = flags & ~0x1F8;
    int i;
    float levels[2];
    int mask = flags;
    if ((flags & 0x1F8) == 0) {
        mask = flags | 0x1F8;
    }
    if (mask & 0x10) {
        *((char*)&sndgs + 0x1FA + index * 0x14) = value;
    }
    if (mask & 0x20) {
        *((char*)&sndgs + 0x20E + index * 0x14) = value;
    }
    if (mask & 0x40) {
        *((char*)&sndgs + 0x222 + index * 0x14) = value;
    }
    SNDSYS_entercritical();
    if (mask & 0x40) {
        levels[0] = (float)value * 0.0078740157f;
        levels[1] = levels[0];
        func_003B84E0(index, 8, 0, levels);
    }
    for (i = 0; i < sndgs.Unknown17E; i++) {
        SNDfxlevel(*(int*)((char*)sndgs.chan + i * 0x8C), index, ((char*)sndgs.chan)[i * 0x8C + index + 0x61]);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
