#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AF480", func_002AF480);
#ifdef SKIP_ASM
// The word at +0x14 of the D_004D3E98 entry, or -8 for an empty slot.
extern "C" int func_002AF480(int index)
{
    int* entry = D_004D3E98[index];
    if (entry != 0)
        return entry[5];
    return -8;
}
#endif
