#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395328", GetDisplayMode__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayMode()
{
    return CurrentDisplayMode;
}
#endif
