#include "common.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("_Unknown/func_0038DEE8", CreateAmbient__12cPS2LightManiRC5tARGBf);
#ifdef SKIP_ASM
void cPS2LightMan::CreateAmbient(int index, const tARGB& colour, float intensity)
{
    GetLightObj(index)->CreateAmbient(colour, intensity);
}
#endif
