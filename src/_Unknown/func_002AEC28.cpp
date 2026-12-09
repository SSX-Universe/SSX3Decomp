#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AEC28", func_002AEC28);
#ifdef SKIP_ASM
// Sets the byte at +0x65 of the D_004D3E98 entry and returns 1, or -8 for an empty slot.
extern "C" int func_002AEC28(int index)
{
    int* entry = D_004D3E98[index];
    if (entry == 0)
        return -8;
    reinterpret_cast<char*>(entry)[0x65] = 1;
    return 1;
}
#endif
