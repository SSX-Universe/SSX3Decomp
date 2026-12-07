#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_003953B8", GetNetMatrix__15cPS2GraphicsMan);
#ifdef SKIP_ASM
t4Matrix cPS2GraphicsMan::GetNetMatrix()
{
    ComputeNetMatrix();
    return Unknown58A0;
}
#endif
