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

INCLUDE_ASM("render/playerlights", AddAmbient__13cPlayerLightsRC4tRGB);
#ifdef SKIP_ASM
void cPlayerLights::AddAmbient(const tRGB& colour)
{
    mExtraAmbientLight.R += colour.R;
    mExtraAmbientLight.G += colour.G;
    mExtraAmbientLight.B += colour.B;
}
#endif

INCLUDE_ASM("render/playerlights", AddDirectional__13cPlayerLightsRC8t4VectorRC4tRGB);
#ifdef SKIP_ASM
void cPlayerLights::AddDirectional(const t4Vector& direction, const tRGB& colour)
{
    mDirectionalLightColours[mNumDirectionalLights] = colour;
    mDirectionalLightDirections[mNumDirectionalLights] = direction;
    mNumDirectionalLights++;
}
#endif

INCLUDE_ASM("render/playerlights", PlayerIsAdditive__13cPlayerLightsb);
#ifdef SKIP_ASM
void cPlayerLights::PlayerIsAdditive(bool additive)
{
    mPlayerIsAdditive = additive;
}
#endif

INCLUDE_ASM("render/playerlights", BoardIsAdditive__13cPlayerLightsb);
#ifdef SKIP_ASM
void cPlayerLights::BoardIsAdditive(bool additive)
{
    mBoardIsAdditive = additive;
}
#endif

