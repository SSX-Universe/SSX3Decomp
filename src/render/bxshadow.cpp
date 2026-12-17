#include "common.h"
#include "eamath.h"
#include "render/bxshadow.h"
#include "render/graphicsman.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#include "render/bezierman.h"
#include "visualfx/splashfx.h"
#include "render/depthfog.h"
#include "render/detailsystem.h"

// The settings of the effects defined in this file (PSP names) and the bone-bounds limits, in retail .sdata order.
cBezierMan* cBezierMan::TheBezierMan = 0;
int cSplashToggles::m_Enable = 1;
int cSplashToggles::m_Render = 1;
int cSplashToggles::m_NumDrops = 30;
int cSplashToggles::m_NumIceCrystals = 24;
float cSplashToggles::m_PercentageIceCrystal = 0.6f;
float cSplashToggles::m_PercentageIceCrystalSpawnChance = 0.01f;
int cSplashToggles::m_IceCrystalMinGrouping = 1;
int cSplashToggles::m_IceCrystalMaxGrouping = 3;
int cSplashToggles::m_MaxSpawnPerCrystal = 2;
float cSplashToggles::m_FarthestImpactDistance = 450.0f;
float cSplashToggles::m_LowestImpactItensity = 105.0f;
float cSplashToggles::m_MinimumSnowfallForImpacts = 1.0f;
float cSplashToggles::m_ImpactMultiplier = 1.1f;
float cSplashToggles::m_LowestSnowfallAmount = 1.5f;
float cSplashToggles::m_SnowfallMultiplier = 0.015f;
float cSplashToggles::m_MinVelocityForPushoff = 50.0f;
float cSplashToggles::m_DropMinLifeSpan = 6.0f;
float cSplashToggles::m_DropMaxLifeSpan = 9.0f;
float cSplashToggles::m_DropMinSize = 4.0f;
float cSplashToggles::m_DropMaxSize = 6.0f;
float cSplashToggles::m_DropMaxWidthHeightDifference = 10.0f;
float cSplashToggles::m_DropMinVelocityJiggleX = -0.03f;
float cSplashToggles::m_DropMaxVelocityJiggleX = 0.03f;
float cSplashToggles::m_DropMinVelocityJiggleY = -0.01f;
float cSplashToggles::m_DropMaxVelocityJiggleY = 0.04f;
float cSplashToggles::m_DropMinSizeGrowth = -0.03f;
float cSplashToggles::m_DropMaxSizeGrowth = 0.07f;
float cSplashToggles::m_DropMinPushOffSpeed = 0.02f;
float cSplashToggles::m_DropMaxPushOffSpeed = 0.07f;
float cSplashToggles::m_DropMaxVelocity = 6.0f;
float cSplashToggles::m_DropMinVelocityUsage = 0.0f;
float cSplashToggles::m_DropMaxVelocityUsage = 1.0f;
float cSplashToggles::m_DropMaxRotationChange = 360.0f;
float cSplashToggles::m_CrystalGroupSpacingX = 18.0f;
float cSplashToggles::m_CrystalGroupSpacingY = 14.0f;
float cSplashToggles::m_CrystalMinLifeSpan = 8.0f;
float cSplashToggles::m_CrystalMaxLifeSpan = 12.0f;
float cSplashToggles::m_CrystalMinSize = 6.0f;
float cSplashToggles::m_CrystalMaxSize = 10.0f;
float cSplashToggles::m_CrystalMaxWidthHeightDifference = 15.0f;
float cSplashToggles::m_CrystalMinVelocityJiggleX = -0.01f;
float cSplashToggles::m_CrystalMaxVelocityJiggleX = 0.01f;
float cSplashToggles::m_CrystalMinVelocityJiggleY = 0.0f;
float cSplashToggles::m_CrystalMaxVelocityJiggleY = 0.025f;
float cSplashToggles::m_CrystalMinJiggleTime = 1.5f;
float cSplashToggles::m_CrystalMaxJiggleTime = 4.0f;
float cSplashToggles::m_CrystalMinSizeGrowth = -0.05f;
float cSplashToggles::m_CrystalMaxSizeGrowth = 0.1f;
float cSplashToggles::m_CrystalMinPushOffSpeed = 0.02f;
float cSplashToggles::m_CrystalMaxPushOffSpeed = 0.02f;
float cSplashToggles::m_CrystalMaxVelocity = 5.0f;
float cSplashToggles::m_CrystalMaxRotationChange = 360.0f;
#ifndef SKIP_ASM
// REVISIT (asm-only data, allowed 2026-12-16 as an exception; listed in docs/problematic_functions.md): these are
// CalculateShadowProjection's FLT_MAX / -FLT_MAX literals. The asm still reaches them by name; the C++ body uses the
// literals, which GCC places in .sdata itself. No C++ declaration puts them at retail's addresses (worker C).
float kShadowBoundsMin = 3.4028235e+38f; // FLT_MAX: the starting minimum of the bone bounds
float kShadowBoundsMax = -3.4028235e+38f; // -FLT_MAX: the starting maximum
#endif
int cDepthFog::m_Enable = 1;
int cDepthFog::m_OverrideWP = 0;
float cDepthFog::m_NearPlane = 8500.0f;
float cDepthFog::m_FarPlane = 30000.0f;
int cDepthFog::m_Exponent = 1;
float cDepthFog::m_Density = 5.0f;
float cDepthFog::m_XBoxDensityScale = 0.8f;
int cDetailSystem::m_Enable = 1;
float cDetailSystem::m_SpinScale = -0.0045f;
float cDetailSystem::m_PS2SparkleCount = 8.0f;
float cDetailSystem::m_PS2SparkleSize = 10.0f;
float cDetailSystem::m_PS2MinSparkleSize = 0.0f;
float cDetailSystem::m_PS2MaxSparkleSize = 3.0f;
float cDetailSystem::m_XBoxNumSparkles = 8.0f;
float cDetailSystem::m_XBoxSize = 10.0f;
float cDetailSystem::m_XBoxMinSize = 0.0f;
float cDetailSystem::m_XBoxMaxSize = 3.0f;

INCLUDE_ASM("render/bxshadow", InitBones__13cPlayerShadowiiiiii);
#ifdef SKIP_ASM
void cPlayerShadow::InitBones(int Head, int LHand, int RHand, int LFoot, int RFoot, int Hips)
{
    ShadowBone[0] = Head;
    ShadowBone[1] = LHand;
    ShadowBone[2] = RHand;
    ShadowBone[3] = LFoot;
    ShadowBone[4] = RFoot;
    ShadowBone[5] = Hips;
}
#endif

INCLUDE_ASM("render/bxshadow", CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector);
#ifdef SKIP_ASM

// The matrix times a column vector, in plain floats. The PSP's t4mat::operator*(const t4vect&) is the VU0 row
// form in vector.h, so these two stay local (no PSP counterpart found).
static inline t4Vector transform(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    result.Vector.X = v.Vector.X * m.Matrix.M[0][0] + v.Vector.Y * m.Matrix.M[0][1] + v.Vector.Z * m.Matrix.M[0][2] + v.Vector.W * m.Matrix.M[0][3];
    result.Vector.Y = v.Vector.X * m.Matrix.M[1][0] + v.Vector.Y * m.Matrix.M[1][1] + v.Vector.Z * m.Matrix.M[1][2] + v.Vector.W * m.Matrix.M[1][3];
    result.Vector.Z = v.Vector.X * m.Matrix.M[2][0] + v.Vector.Y * m.Matrix.M[2][1] + v.Vector.Z * m.Matrix.M[2][2] + v.Vector.W * m.Matrix.M[2][3];
    result.Vector.W = v.Vector.X * m.Matrix.M[3][0] + v.Vector.Y * m.Matrix.M[3][1] + v.Vector.Z * m.Matrix.M[3][2] + v.Vector.W * m.Matrix.M[3][3];
    return result;
}

// The same without the fourth column: the rotation part times v, keeping v's w.
static inline t4Vector rotate(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    result.Vector.X = v.Vector.X * m.Matrix.M[0][0] + v.Vector.Y * m.Matrix.M[0][1] + v.Vector.Z * m.Matrix.M[0][2];
    result.Vector.Y = v.Vector.X * m.Matrix.M[1][0] + v.Vector.Y * m.Matrix.M[1][1] + v.Vector.Z * m.Matrix.M[1][2];
    result.Vector.Z = v.Vector.X * m.Matrix.M[2][0] + v.Vector.Y * m.Matrix.M[2][1] + v.Vector.Z * m.Matrix.M[2][2];
    result.Vector.W = v.Vector.W;
    return result;
}

// 98.90%: stack slots of the loop's vectors and the unused zero vector (see docs/problematic_functions.md). Uses the
// asm-only kShadowBoundsMin/Max exception above (REVISIT).
// Projects the shadow along lightDir onto a plane through pos: builds the light's view (mProjMat), fits it to the
// tracked bones (ShadowBone) with a 70-unit margin, and builds the clip, UV and texel projections from it.
void cPlayerShadow::CalculateShadowProjection(const t3Vector& objPos, const t3Vector& objUp, const t3Vector& lightNorm,
                                              const t4Matrix* pBones, const t4Vector* pHotSpot)
{
    mObjUp = !objUp;
    mProjNorm = !lightNorm;
    // The PSP build moves the plane along the normal by a local distance that is always 0 (pos - norm * 0).
    float distance = 0.0f;
    mProjPos = objPos - t3Vector(distance, distance, distance);
    mProjD = -mProjNorm * mProjPos;
    if (mObjUp == mProjNorm || mObjUp == -mProjNorm) {
        mObjUp.Vector.X += 0.01f;
    }
    mProjRight = !(mObjUp % mProjNorm);
    mProjUp = !(mProjNorm % mProjRight);

    mProjMat.Matrix.M[0][0] = mProjRight.Vector.X;
    mProjMat.Matrix.M[0][1] = mProjRight.Vector.Y;
    mProjMat.Matrix.M[0][2] = mProjRight.Vector.Z;
    mProjMat.Matrix.M[1][0] = mProjUp.Vector.X;
    mProjMat.Matrix.M[1][1] = mProjUp.Vector.Y;
    mProjMat.Matrix.M[1][2] = mProjUp.Vector.Z;
    mProjMat.Matrix.M[2][0] = mProjNorm.Vector.X;
    mProjMat.Matrix.M[2][1] = mProjNorm.Vector.Y;
    mProjMat.Matrix.M[2][2] = mProjNorm.Vector.Z;
    mProjMat.Matrix.M[3][0] = 0.0f;
    mProjMat.Matrix.M[3][1] = 0.0f;
    mProjMat.Matrix.M[3][2] = 0.0f;
    mProjMat.Matrix.M[3][3] = 1.0f;
    t4Vector trans = rotate(mProjMat, t4Vector(mProjPos, 1.0f));
    mProjMat.Matrix.M[0][3] = -trans.Vector.X;
    mProjMat.Matrix.M[1][3] = -trans.Vector.Y;
    mProjMat.Matrix.M[2][3] = -trans.Vector.Z;

    float minX = 3.4028235e+38f;
    float minY = 3.4028235e+38f;
    float minZ = 3.4028235e+38f;
    float maxX = -3.4028235e+38f;
    float maxY = -3.4028235e+38f;
    float maxZ = -3.4028235e+38f;
    for (int i = 0; i < 6; i++) {
        t4Vector p = transform(mProjMat, pBones[ShadowBone[i]].getOffset());
        if (p.Vector.X < minX) {
            minX = p.Vector.X;
        }
        if (maxX < p.Vector.X) {
            maxX = p.Vector.X;
        }
        if (p.Vector.Y < minY) {
            minY = p.Vector.Y;
        }
        if (maxY < p.Vector.Y) {
            maxY = p.Vector.Y;
        }
        if (p.Vector.Z < minZ) {
            minZ = p.Vector.Z;
        }
        if (maxZ < p.Vector.Z) {
            maxZ = p.Vector.Z;
        }
    }
    mDXL = minX - 70.0f;
    mDXR = maxX + 70.0f;
    mDYD = minY - 70.0f;
    mDYU = maxY + 70.0f;

    t4Matrix m;
    m.Matrix.M[0][0] = 2.0f / (mDXR - mDXL);
    m.Matrix.M[0][1] = 0.0f;
    m.Matrix.M[0][2] = 0.0f;
    m.Matrix.M[0][3] = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Matrix.M[1][0] = 0.0f;
    m.Matrix.M[1][1] = 2.0f / (mDYU - mDYD);
    m.Matrix.M[1][2] = 0.0f;
    m.Matrix.M[1][3] = -(mDYU + mDYD) / (mDYU - mDYD);
    m.Matrix.M[2][0] = 0.0f;
    m.Matrix.M[2][1] = 0.0f;
    m.Matrix.M[2][2] = 0.00066688895f;
    m.Matrix.M[2][3] = -1.0006669f;
    m.Matrix.M[3][0] = 0.0f;
    m.Matrix.M[3][1] = 0.0f;
    m.Matrix.M[3][2] = 0.0f;
    m.Matrix.M[3][3] = 1.0f;
    mCProjMat = mProjMat * m;

    m.Matrix.M[0][0] = 1.0f / (mDXR - mDXL);
    m.Matrix.M[0][1] = 0.0f;
    m.Matrix.M[0][2] = 0.0f;
    m.Matrix.M[0][3] = -mDXL / (mDXR - mDXL);
    m.Matrix.M[1][0] = 0.0f;
    m.Matrix.M[1][1] = -1.0f / (mDYU - mDYD);
    m.Matrix.M[1][2] = 0.0f;
    m.Matrix.M[1][3] = mDYD / (mDYU - mDYD) + 1.0f;
    m.Matrix.M[2][0] = 0.0f;
    m.Matrix.M[2][1] = 0.0f;
    m.Matrix.M[2][2] = 0.0f;
    m.Matrix.M[2][3] = 1.0f;
    m.Matrix.M[3][0] = 0.0f;
    m.Matrix.M[3][1] = 0.0f;
    m.Matrix.M[3][2] = 0.0f;
    m.Matrix.M[3][3] = 1.0f;
    mUVProjMat = mProjMat * m;

    m.Matrix.M[0][0] = 2.0f / (mDXR - mDXL);
    m.Matrix.M[0][1] = 0.0f;
    m.Matrix.M[0][2] = 0.0f;
    m.Matrix.M[0][3] = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Matrix.M[1][0] = 0.0f;
    m.Matrix.M[1][1] = -2.0f / (mDYU - mDYD);
    m.Matrix.M[1][2] = 0.0f;
    m.Matrix.M[1][3] = (mDYU + mDYD) / (mDYU - mDYD);
    m.Matrix.M[2][0] = 0.0f;
    m.Matrix.M[2][1] = 0.0f;
    m.Matrix.M[2][2] = 0.0f;
    m.Matrix.M[2][3] = 1.0f;
    m.Matrix.M[3][0] = 0.0f;
    m.Matrix.M[3][1] = 0.0f;
    m.Matrix.M[3][2] = 0.0f;
    m.Matrix.M[3][3] = 1.0f;
    mTUVProjMat = mProjMat * m;

    mTUVScale.Vector.X = mShadowTexWidth * 0.5f;
    mTUVScale.Vector.Y = mShadowTexHeight * 0.5f;
    mTUVScale.Vector.Z = 0.0f;
    mTUVScale.Vector.W = 0.0f;
    mTUVTrans.Vector.X = 2048.0f;
    mTUVTrans.Vector.Y = 2048.0f;
    mTUVTrans.Vector.Z = 0.0f;
    mTUVTrans.Vector.W = 0.0f;

    mCProjMat.transpose();
    mTUVProjMat.transpose();
    mUVProjMat.transpose();
}
#endif

INCLUDE_ASM("render/bxshadow", AddShadow__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::AddShadow()
{
    GrMan->AddProjectiveTexture(t4Vector(mProjPos, 1.0f), mCProjMat, mUVProjMat, 1.0f,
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
        static_cast<cPS2GraphicsMan*>(GrMan)->mTexMan->UnlockTexture(mLockTexture);
        GrMan->RemoveTexture(mLockTexture);
        mLockTexture = -1;
    }
}
#endif

INCLUDE_ASM("render/bxshadow", LockShadowTexture__13cPlayerShadow);
#ifdef SKIP_ASM
// Gets the texture the shadow is rendered into, the first time it is needed.
void cPlayerShadow::LockShadowTexture()
{
    if (mLockTexture < 0) {
        mLockTexture = GrMan->AddLockedFrameTexture(mShadowTexWidth, mShadowTexHeight, GM_TEXEL_ARGB1555);
    }
}
#endif
