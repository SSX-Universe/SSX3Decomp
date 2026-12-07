#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395500", GetIrradiance__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cIrradiance& cPS2GraphicsMan::GetIrradiance()
{
    return *reinterpret_cast<cIrradiance*>(mIrradiance);
}
#endif
