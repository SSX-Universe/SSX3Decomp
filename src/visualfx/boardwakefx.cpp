#include "common.h"
#include "visualfx/boardwakefx.h"
#include "visualfx/renderstateman.h"
#include "eamath.h"

INCLUDE_ASM("visualfx/boardwakefx", __12cBoardWakeFXi);

INCLUDE_ASM("visualfx/boardwakefx", _$_12cBoardWakeFX);
#ifdef SKIP_ASM
cBoardWakeFX::~cBoardWakeFX()
{
    delete[] mWakeLines;
    delete[] mWakeVerts[0];
}
#endif

INCLUDE_ASM("visualfx/boardwakefx", reset__12cBoardWakeFX);
#ifdef SKIP_ASM
// A rider with a view gets a longer, finer wake. The strips are rebuilt when the segment count changes.
void cBoardWakeFX::reset()
{
    int oldSegs = mWakeLineSegs;
    if (ViewIndex >= 0) {
        mWakeLineSegs = 5;
        mWakeMaxNumLines = 32;
        mWakeLife = 1.25f;
    } else {
        mWakeLineSegs = 4;
        mWakeMaxNumLines = 22;
        mWakeLife = 0.8f;
    }
    mGroundColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    mWakeRandomnessSeed = 0.0f;
    mNumWakeLines = 0;
    mCurrentWakeLine = 0;
    mWasSpraying = false;
    mWakeLength = 0;
    mWakeParams.Clear();
    if (oldSegs != mWakeLineSegs) {
        for (int j = 0; j < 5; j++) {
            float u = 0.99f - static_cast<float>(j) * (0.98f / static_cast<float>(mWakeLineSegs - 1));
            for (int i = 0; i < 32; i++) {
                mWakeVerts[j][i].u = 0.0f;
                mWakeVerts[j][i].v = u;
                mWakeVerts[j][i].one = 1.0f;
                mWakeVerts[j][i].pad = 0.0f;
            }
            mPreCalculatedGravityMultiplier[j] =
                static_cast<float>(j) / static_cast<float>(mWakeLineSegs - 1) * -25.000002f;
        }
    }
}
#endif

INCLUDE_ASM("visualfx/boardwakefx", update__12cBoardWakeFX);

INCLUDE_ASM("visualfx/boardwakefx", render__12cBoardWakeFX);

INCLUDE_ASM("visualfx/boardwakefx", fillCurrentSeg__12cBoardWakeFXRC8t4VectorT1f);
#ifdef SKIP_ASM
// Fills the current wake line: its spray velocities along the strips and the strip vertices' position and alpha.
void cBoardWakeFX::fillCurrentSeg(const t4Vector& pos, const t4Vector& unused, float extraVelocityFactor)
{
    float noise = perlinNoise(mWakeRandomnessSeed, 3);
    tWakeLine& line = mWakeLines[mCurrentWakeLine];
    line.mAge = 0.0f;
    line.mVel[0] = t4Vector::Zero;
    float speed = mWakeParams.mSpeed * (noise * 0.25f + 1.0f);
    line.mAngleCorrection = (-mWakeParams.mForward * ~Velocity - -Velocity) * 0.85f;
    for (int i = 0; i < mWakeLineSegs; i++) {
        float t = static_cast<float>(i) / static_cast<float>(mWakeLineSegs - 1);
        float side = t * t;
        if (i == mWakeLineSegs - 1) {
            t *= 0.9f;
        }
        line.mVel[i] = speed * (mWakeParams.mSide * side * 0.75f + mWakeParams.mUp * t);
    }
    mWakeVerts[0][mCurrentWakeLine].p = pos - GroundNormal * 5.0f;
    mWakeVerts[0][mCurrentWakeLine].a = static_cast<int>(mWakeParams.mAlpha * 128.0f);
    for (int j = 1; j < mWakeLineSegs; j++) {
        mWakeVerts[j][mCurrentWakeLine].p = mWakeVerts[0][mCurrentWakeLine].p;
        mWakeVerts[j][mCurrentWakeLine].a = mWakeVerts[0][mCurrentWakeLine].a;
    }
    line.mExtraInitalVelocityFactor = extraVelocityFactor;
}
#endif

INCLUDE_ASM("visualfx/boardwakefx", createSeg__12cBoardWakeFXPC9tSurfDataRC8t4Vector);
#ifdef SKIP_ASM
// Starts a new wake line: it takes the ground colour of the rider's render state and the next stretch of the
// strip texture.
void cBoardWakeFX::createSeg(const tSurfData* surface, const t4Vector& pos)
{
    mWakeRandomnessSeed += 1.0f / 30.0f;
    if (mWakeRandomnessSeed >= 4.0f) {
        mWakeRandomnessSeed -= 4.0f;
    }
    if (mNumWakeLines < mWakeMaxNumLines) {
        mNumWakeLines++;
    }
    mCurrentWakeLine = (mCurrentWakeLine + mWakeMaxNumLines - 1) % mWakeMaxNumLines;

    tARGB colour = cRenderStateMan::m_state[getAIIndex()].m_colour;
    colour.A *= 2.0f;
    colour.R *= 2.0f;
    colour.G *= 2.0f;
    colour.B *= 2.0f;
    // Each channel clamped to 0..1 (the PSP calls tARGB::bracket(0, 1)).
    float lo = 0.0f;
    float hi = 1.0f;
    colour.R = colour.R >= lo ? EA::Math::fMin(colour.R, hi) : lo;
    colour.G = colour.G >= lo ? EA::Math::fMin(colour.G, hi) : lo;
    colour.B = colour.B >= lo ? EA::Math::fMin(colour.B, hi) : lo;
    colour.A = colour.A >= lo ? EA::Math::fMin(colour.A, hi) : lo;
    mGroundColour = colour;

    mWakeVerts[0][mCurrentWakeLine].u = static_cast<float>(mWakeLength) * 0.5f;
    mWakeVerts[0][mCurrentWakeLine].u -=
        static_cast<int>(mWakeVerts[0][mCurrentWakeLine].u * (1.0f / 64.0f)) * 64.0f + 32.0f;
    mWakeVerts[0][mCurrentWakeLine].r = static_cast<int>(mGroundColour.R * 128.0f);
    mWakeVerts[0][mCurrentWakeLine].g = static_cast<int>(mGroundColour.G * 128.0f);
    mWakeVerts[0][mCurrentWakeLine].b = static_cast<int>(mGroundColour.B * 128.0f);
    for (int j = 1; j < 5; j++) {
        mWakeVerts[j][mCurrentWakeLine].u = mWakeVerts[0][mCurrentWakeLine].u;
        mWakeVerts[j][mCurrentWakeLine].r = mWakeVerts[0][mCurrentWakeLine].r;
        mWakeVerts[j][mCurrentWakeLine].g = mWakeVerts[0][mCurrentWakeLine].g;
        mWakeVerts[j][mCurrentWakeLine].b = mWakeVerts[0][mCurrentWakeLine].b;
    }
    mWakeLength++;
}
#endif

INCLUDE_ASM("visualfx/boardwakefx", Clear__Q212cBoardWakeFX11cWakeParams);
#ifdef SKIP_ASM
void cBoardWakeFX::cWakeParams::Clear()
{
    mAlpha = 0.0f;
    mSpeed = 0.0f;
    mUp = t4Vector::Zero;
    mForward = t4Vector::Zero;
    mSide = t4Vector::Zero;
}
#endif

INCLUDE_RODATA("visualfx/boardwakefx", D_00487968);

INCLUDE_RODATA("visualfx/boardwakefx", D_00487980);

