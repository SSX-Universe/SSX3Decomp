#include "common.h"
#include "eamath.h"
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
#ifdef SKIP_ASM
extern float D_004A431C[]; // FLT_MAX: the starting minimum of the bone bounds
extern float D_004A4320[]; // -FLT_MAX: the starting maximum

// t3vect operators of the PSP build that vector.h doesn't declare.
static inline float dot(const t3Vector& a, const t3Vector& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline t3Vector cross(const t3Vector& a, const t3Vector& b)
{
    return t3Vector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline t3Vector negate(const t3Vector& a)
{
    return t3Vector(-a.x, -a.y, -a.z);
}

static inline bool equal(const t3Vector& a, const t3Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// The matrix times a column vector, in plain floats.
static inline t4Vector transform(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    result.x = v.x * m.Unknown00[0][0] + v.y * m.Unknown00[0][1] + v.z * m.Unknown00[0][2] + v.w * m.Unknown00[0][3];
    result.y = v.x * m.Unknown00[1][0] + v.y * m.Unknown00[1][1] + v.z * m.Unknown00[1][2] + v.w * m.Unknown00[1][3];
    result.z = v.x * m.Unknown00[2][0] + v.y * m.Unknown00[2][1] + v.z * m.Unknown00[2][2] + v.w * m.Unknown00[2][3];
    result.w = v.x * m.Unknown00[3][0] + v.y * m.Unknown00[3][1] + v.z * m.Unknown00[3][2] + v.w * m.Unknown00[3][3];
    return result;
}

// The same without the fourth column: the rotation part times v, keeping v's w.
static inline t4Vector rotate(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    result.x = v.x * m.Unknown00[0][0] + v.y * m.Unknown00[0][1] + v.z * m.Unknown00[0][2];
    result.y = v.x * m.Unknown00[1][0] + v.y * m.Unknown00[1][1] + v.z * m.Unknown00[1][2];
    result.z = v.x * m.Unknown00[2][0] + v.y * m.Unknown00[2][1] + v.z * m.Unknown00[2][2];
    result.w = v.w;
    return result;
}

// Projects the shadow along lightDir onto a plane through pos: builds the light's view (mProjMat), fits it to the
// tracked bones (ShadowBone) with a 70-unit margin, and builds the clip, UV and texel projections from it.
void cPlayerShadow::CalculateShadowProjection(const t3Vector& pos, const t3Vector& up, const t3Vector& lightDir,
                                              const t4Matrix* skelMatrices, const t4Vector* unknown)
{
    mObjUp = !up;
    mProjNorm = !lightDir;
    // The PSP build moves the plane along the normal by a local distance that is always 0 (pos - norm * 0).
    float distance = 0.0f;
    mProjPos = pos - t3Vector(distance, distance, distance);
    mProjD = dot(negate(mProjNorm), mProjPos);
    if (equal(mObjUp, mProjNorm) || equal(mObjUp, negate(mProjNorm))) {
        mObjUp.x += 0.01f;
    }
    mProjRight = !cross(mObjUp, mProjNorm);
    mProjUp = !cross(mProjNorm, mProjRight);

    mProjMat.Unknown00[0][0] = mProjRight.x;
    mProjMat.Unknown00[0][1] = mProjRight.y;
    mProjMat.Unknown00[0][2] = mProjRight.z;
    mProjMat.Unknown00[1][0] = mProjUp.x;
    mProjMat.Unknown00[1][1] = mProjUp.y;
    mProjMat.Unknown00[1][2] = mProjUp.z;
    mProjMat.Unknown00[2][0] = mProjNorm.x;
    mProjMat.Unknown00[2][1] = mProjNorm.y;
    mProjMat.Unknown00[2][2] = mProjNorm.z;
    mProjMat.Unknown00[3][0] = 0.0f;
    mProjMat.Unknown00[3][1] = 0.0f;
    mProjMat.Unknown00[3][2] = 0.0f;
    mProjMat.Unknown00[3][3] = 1.0f;
    t4Vector trans;
    trans = rotate(mProjMat, t4Vector(mProjPos, 1.0f));
    mProjMat.Unknown00[0][3] = -trans.x;
    mProjMat.Unknown00[1][3] = -trans.y;
    mProjMat.Unknown00[2][3] = -trans.z;

    float minX = D_004A431C[0];
    float minY = D_004A431C[0];
    float minZ = D_004A431C[0];
    float maxX = D_004A4320[0];
    float maxY = D_004A4320[0];
    float maxZ = D_004A4320[0];
    for (int i = 0; i < 6; i++) {
        t4Vector bone = skelMatrices[ShadowBone[i]].getOffset();
        t4Vector p = transform(mProjMat, bone);
        if (p.x < minX) {
            minX = p.x;
        }
        if (maxX < p.x) {
            maxX = p.x;
        }
        if (p.y < minY) {
            minY = p.y;
        }
        if (maxY < p.y) {
            maxY = p.y;
        }
        if (p.z < minZ) {
            minZ = p.z;
        }
        if (maxZ < p.z) {
            maxZ = p.z;
        }
    }
    mDXL = minX - 70.0f;
    mDXR = maxX + 70.0f;
    mDYD = minY - 70.0f;
    mDYU = maxY + 70.0f;

    t4Matrix m;
    m.Unknown00[0][0] = 2.0f / (mDXR - mDXL);
    m.Unknown00[0][1] = 0.0f;
    m.Unknown00[0][2] = 0.0f;
    m.Unknown00[0][3] = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Unknown00[1][0] = 0.0f;
    m.Unknown00[1][1] = 2.0f / (mDYU - mDYD);
    m.Unknown00[1][2] = 0.0f;
    m.Unknown00[1][3] = -(mDYU + mDYD) / (mDYU - mDYD);
    m.Unknown00[2][0] = 0.0f;
    m.Unknown00[2][1] = 0.0f;
    m.Unknown00[2][2] = 0.00066688895f;
    m.Unknown00[2][3] = -1.0006669f;
    m.Unknown00[3][0] = 0.0f;
    m.Unknown00[3][1] = 0.0f;
    m.Unknown00[3][2] = 0.0f;
    m.Unknown00[3][3] = 1.0f;
    mCProjMat = mProjMat * m;

    m.Unknown00[0][0] = 1.0f / (mDXR - mDXL);
    m.Unknown00[0][1] = 0.0f;
    m.Unknown00[0][2] = 0.0f;
    m.Unknown00[0][3] = -mDXL / (mDXR - mDXL);
    m.Unknown00[1][0] = 0.0f;
    m.Unknown00[1][1] = -1.0f / (mDYU - mDYD);
    m.Unknown00[1][2] = 0.0f;
    m.Unknown00[1][3] = mDYD / (mDYU - mDYD) + 1.0f;
    m.Unknown00[2][0] = 0.0f;
    m.Unknown00[2][1] = 0.0f;
    m.Unknown00[2][2] = 0.0f;
    m.Unknown00[2][3] = 1.0f;
    m.Unknown00[3][0] = 0.0f;
    m.Unknown00[3][1] = 0.0f;
    m.Unknown00[3][2] = 0.0f;
    m.Unknown00[3][3] = 1.0f;
    mUVProjMat = mProjMat * m;

    m.Unknown00[0][0] = 2.0f / (mDXR - mDXL);
    m.Unknown00[0][1] = 0.0f;
    m.Unknown00[0][2] = 0.0f;
    m.Unknown00[0][3] = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Unknown00[1][0] = 0.0f;
    m.Unknown00[1][1] = -2.0f / (mDYU - mDYD);
    m.Unknown00[1][2] = 0.0f;
    m.Unknown00[1][3] = (mDYU + mDYD) / (mDYU - mDYD);
    m.Unknown00[2][0] = 0.0f;
    m.Unknown00[2][1] = 0.0f;
    m.Unknown00[2][2] = 0.0f;
    m.Unknown00[2][3] = 1.0f;
    m.Unknown00[3][0] = 0.0f;
    m.Unknown00[3][1] = 0.0f;
    m.Unknown00[3][2] = 0.0f;
    m.Unknown00[3][3] = 1.0f;
    mTUVProjMat = mProjMat * m;

    mTUVScale.x = mShadowTexWidth * 0.5f;
    mTUVScale.y = mShadowTexHeight * 0.5f;
    mTUVScale.z = 0.0f;
    mTUVScale.w = 0.0f;
    mTUVTrans.x = 2048.0f;
    mTUVTrans.y = 2048.0f;
    mTUVTrans.z = 0.0f;
    mTUVTrans.w = 0.0f;

    mCProjMat.transpose();
    mTUVProjMat.transpose();
    mUVProjMat.transpose();
}
#endif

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

