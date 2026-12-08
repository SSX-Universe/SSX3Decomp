#include "common.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("_Unknown/func_0038DF98", CreatePoint__12cPS2LightManiRC5tARGBRC8t3Vectorfi);
#ifdef SKIP_ASM
void cPS2LightMan::CreatePoint(int index, const tARGB& colour, const t3Vector& position, float radius, int flags)
{
    GetLightObj(index)->CreatePoint(colour, position, radius, flags);
}
#endif
