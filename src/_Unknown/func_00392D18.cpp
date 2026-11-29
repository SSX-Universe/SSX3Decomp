#include "common.h"
#include "render/playerlights.h"

INCLUDE_ASM("_Unknown/func_00392D18", Clear__13cPlayerLights);
#ifdef SKIP_ASM
void cPlayerLights::Clear()
{
    mNumDirectionalLights = 0;
    mExtraAmbientLight = tRGB(0.0f, 0.0f, 0.0f);
    mPlayerIsAdditive = false;
    mBoardIsAdditive = false;
}
#endif
