#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395420", ClearProjTextures__15cPS2GraphicsMan);

#ifdef SKIP_ASM
void cPS2GraphicsMan::ClearProjTextures()
{
    NumProjTextures = 0;
}
#endif
