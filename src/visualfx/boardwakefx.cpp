#include "common.h"
#include "visualfx/boardwakefx.h"

INCLUDE_ASM("visualfx/boardwakefx", __12cBoardWakeFXi);

INCLUDE_ASM("visualfx/boardwakefx", func_002DCDA0);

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
                mWakeVerts[j][i].colour = 0;
                mWakeVerts[j][i].u = u;
                mWakeVerts[j][i].v = 1.0f;
                mWakeVerts[j][i].Unknown0C = 0;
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

INCLUDE_ASM("visualfx/boardwakefx", createSeg__12cBoardWakeFXPC9tSurfDataRC8t4Vector);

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

