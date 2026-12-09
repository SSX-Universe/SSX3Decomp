#include "common.h"
#include "sound/musicsys.h"

void func_002AEFA8(int arg); // runs when the slot is stopped (see func_002AEFA8__Fi)

INCLUDE_ASM("_Unknown/func_002AEBD0", func_002AEBD0__Fi);
#ifdef SKIP_ASM
// The word at +0x58 of the D_004D3E98 entry (refreshing the slots first when its flag at +0x65 is set), or -8 for an empty slot.
int func_002AEBD0(int index)
{
    if (D_004D3E98[index] != 0) {
        if (reinterpret_cast<char*>(D_004D3E98[index])[0x65] != 0)
            func_002AEFA8(0);
        return D_004D3E98[index][0x58 / 4];
    }
    return -8;
}
#endif
