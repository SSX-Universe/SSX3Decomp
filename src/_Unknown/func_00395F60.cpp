#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395F60", IsRenderReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderReady()
{
    return func_003826E0();
}
#endif
