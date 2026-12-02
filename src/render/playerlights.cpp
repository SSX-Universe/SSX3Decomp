#include "common.h"
#include "render/playerlights.h"

INCLUDE_ASM("render/playerlights", Clear__13cPlayerLights);
#ifdef SKIP_ASM
void cPlayerLights::Clear()
{
    mNumDirectionalLights = 0;
    mExtraAmbientLight = tRGB(0.0f, 0.0f, 0.0f);
    mPlayerIsAdditive = false;
    mBoardIsAdditive = false;
}
#endif

INCLUDE_ASM("render/playerlights", func_00392D58);

INCLUDE_ASM("render/playerlights", AddDirectional__13cPlayerLightsRC8t4VectorRC4tRGB);
#ifdef SKIP_ASM
void cPlayerLights::AddDirectional(const t4Vector& direction, const tRGB& colour)
{
    mDirectionalLightColours[mNumDirectionalLights] = colour;
    mDirectionalLightDirections[mNumDirectionalLights] = direction;
    mNumDirectionalLights++;
}
#endif

INCLUDE_ASM("render/playerlights", func_00392DE0);

INCLUDE_ASM("render/playerlights", BoardIsAdditive__13cPlayerLightsb);
#ifdef SKIP_ASM
void cPlayerLights::BoardIsAdditive(bool additive)
{
    mBoardIsAdditive = additive;
}
#endif

