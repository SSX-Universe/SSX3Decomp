#include "common.h"
#ifdef SKIP_ASM
#include "render/playerlights.h"
#endif

INCLUDE_ASM("_Unknown/func_00392D90", AddDirectional__13cPlayerLightsRC8t4VectorRC4tRGB);
#ifdef SKIP_ASM
void cPlayerLights::AddDirectional(const t4Vector& direction, const tRGB& colour)
{
    mDirectionalLightColours[mNumDirectionalLights] = colour;
    mDirectionalLightDirections[mNumDirectionalLights] = direction;
    mNumDirectionalLights++;
}
#endif
