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
