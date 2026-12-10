#include "common.h"
#include "render/bxps2tex.h"

INCLUDE_ASM("_Unknown/func_00396128", ClearActiveTextures__10cPS2TexMan);
#ifdef SKIP_ASM
// Clears the two slots at 0x1F4C and the one at 0x1F54 (cPS2TexMan::Init does the same inline).
void cPS2TexMan::ClearActiveTextures()
{
    int i;
    for (i = 0; i < 2; i++) {
        Unknown1F4C[i] = -1;
    }
    Unknown1F54 = -1;
}
#endif
