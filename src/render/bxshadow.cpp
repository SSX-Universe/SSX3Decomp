#include "common.h"
#include "render/bxshadow.h"

INCLUDE_ASM("render/bxshadow", InitBones__13cPlayerShadowiiiiii);

INCLUDE_ASM("render/bxshadow", CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector);

INCLUDE_ASM("render/bxshadow", AddShadow__13cPlayerShadow);

INCLUDE_ASM("render/bxshadow", __13cPlayerShadow);
#ifdef SKIP_ASM
cPlayerShadow::cPlayerShadow()
{
    mLockTexture = -1;
    mShadowTexWidth = 0x80;
    mShadowTexHeight = 0x80;
}
#endif

INCLUDE_ASM("render/bxshadow", _$_13cPlayerShadow);

