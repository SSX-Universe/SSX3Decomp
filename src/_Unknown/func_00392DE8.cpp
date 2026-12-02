#include "common.h"
#ifdef SKIP_ASM
#include "render/playerlights.h"
#endif

INCLUDE_ASM("_Unknown/func_00392DE8", BoardIsAdditive__13cPlayerLightsb);
#ifdef SKIP_ASM
void cPlayerLights::BoardIsAdditive(bool additive)
{
    mBoardIsAdditive = additive;
}
#endif
