#include "common.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("_Unknown/func_0038DF38", CreateDirectional__12cPS2LightManiRC5tARGBRC8t3Vectorf);
#ifdef SKIP_ASM
void cPS2LightMan::CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, float intensity)
{
    GetLightObj(index)->CreateDirectional(colour, direction, intensity);
}
#endif
