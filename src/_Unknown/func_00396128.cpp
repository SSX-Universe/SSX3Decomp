#include "common.h"
#include "render/bxps2tex.h"

INCLUDE_ASM("_Unknown/func_00396128", func_00396128__10cPS2TexMan);
#ifdef SKIP_ASM
// 99.14%, see docs/problematic_functions.md.
// Clears the two slots at 0x1F4C and the one at 0x1F54 (cPS2TexMan::func_00366FE8 does the same inline).
void cPS2TexMan::func_00396128()
{
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
}
#endif
