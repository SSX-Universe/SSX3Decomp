#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395318", GetNumDisplayModes__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumDisplayModes()
{
    return NumDisplayModes;
}
#endif
