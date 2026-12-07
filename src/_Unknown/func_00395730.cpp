#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395730", PopView__15cPS2GraphicsMan);

#ifdef SKIP_ASM
void cPS2GraphicsMan::PopView()
{
    CurrentView--;
    mViewStackIdx--;
    Unknown6B90 = 0;
}
#endif
