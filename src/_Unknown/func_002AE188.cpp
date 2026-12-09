#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AE188", func_002AE188);
#ifdef SKIP_ASM
// Clears the D_004D3E98 slots that hold the given entry.
extern "C" void func_002AE188(int* entry)
{
    for (int i = 0; i < 24; i++) {
        if (D_004D3E98[i] == entry)
            D_004D3E98[i] = 0;
    }
}
#endif
