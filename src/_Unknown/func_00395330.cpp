#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395330", GetScreenWidth__15cPS2GraphicsMan);

#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenWidth()
{
    return DisplayModes[CurrentDisplayMode].Unknown88;
}
#endif
