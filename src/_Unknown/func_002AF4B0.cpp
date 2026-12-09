#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AF4B0", func_002AF4B0);
#ifdef SKIP_ASM
// The word at +0x10 of the D_004D3E98 entry, or -8 for an empty slot.
extern "C" int func_002AF4B0(int index)
{
    int* entry = D_004D3E98[index];
    if (entry != 0)
        return entry[4];
    return -8;
}
#endif
