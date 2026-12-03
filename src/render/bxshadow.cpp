#include "common.h"
#include "render/bxshadow.h"
#include "render/graphicsman.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"

INCLUDE_ASM("render/bxshadow", InitBones__13cPlayerShadowiiiiii);
#ifdef SKIP_ASM
void cPlayerShadow::InitBones(int bone0, int bone1, int bone2, int bone3, int bone4, int bone5)
{
    ShadowBone[0] = bone0;
    ShadowBone[1] = bone1;
    ShadowBone[2] = bone2;
    ShadowBone[3] = bone3;
    ShadowBone[4] = bone4;
    ShadowBone[5] = bone5;
}
#endif

INCLUDE_ASM("render/bxshadow", CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector);

INCLUDE_ASM("render/bxshadow", AddShadow__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::AddShadow()
{
    cGraphicsMan::TheGraphicsMan->AddProjectiveTexture(t4Vector(mProjPos, 1.0f), mCProjMat, mUVProjMat, 1.0f,
                                                       mLockTexture);
}
#endif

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
#ifdef SKIP_ASM
cPlayerShadow::~cPlayerShadow()
{
    if (mLockTexture >= 0) {
        static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)->mpTexMan->func_00367B60(mLockTexture);
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mLockTexture);
        mLockTexture = -1;
    }
}
#endif

