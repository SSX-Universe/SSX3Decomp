#include "common.h"
#ifdef SKIP_ASM
#include "ai/riderhandler.h"
#include "animation/animmodel.h"
#include "render/powerupfxtoggles.h"
#endif
#include "visualfx/trickboostfx.h"

INCLUDE_ASM("visualfx/trickboostfx", __13cTrickBoostFXi);
#ifdef SKIP_ASM
cTrickBoostFX::cTrickBoostFX()
{
    func_002EADC0();
}
#endif

INCLUDE_ASM("visualfx/trickboostfx", _$_13cTrickBoostFX);
#ifdef SKIP_ASM
cTrickBoostFX::~cTrickBoostFX()
{
}
#endif

INCLUDE_ASM("visualfx/trickboostfx", func_002EADC0__13cTrickBoostFX);
#ifdef SKIP_ASM
void cTrickBoostFX::func_002EADC0()
{
    mNumActiveBlurBuffers = 0;
    mCurrentBlurBuffer = 0;
}
#endif

INCLUDE_ASM("visualfx/trickboostfx", func_002EADD0__13cTrickBoostFX);
#ifdef SKIP_ASM
// While a trick boost runs, lights the board in blue and, in the air, records the board's outline in a ring
// of three buffers for render to draw as blur trails.
void cTrickBoostFX::func_002EADD0()
{
    float boostSec = TrickBoostSec;
    if (cPowerUpFXToggles::m_TestTrickBoost) {
        boostSec = 10.0f;
    }
    if (boostSec > 0.0f) {
        RiderHandler->BoardIsAdditive(true);
        tRGB colour(2.0f, 2.0f, 2.0f);
        RiderHandler->AddDirectional(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), colour);
    }
    if (boostSec > 0.0f && getMotionState() == MS_Air) {
        mCurrentBlurBuffer = (mCurrentBlurBuffer + 2) % 3;
        int count = mNumActiveBlurBuffers + 1;
        mNumActiveBlurBuffers = count < 4 ? count : 3;
        t4Vector position = AnimModel->SkelMatrices[BoardChildSkelIndex].getOffset();
        t4Vector forward = AnimModel->SkelMatrices[BoardChildSkelIndex].getXAxis();
        t4Vector side = AnimModel->SkelMatrices[BoardChildSkelIndex].getZAxis();
        mConnectVertLeft = position - side * 12.0f;
        mConnectVertRight = position + side * 12.0f;
        mPositionBuffer[mCurrentBlurBuffer][0] = position + forward * 70.0f - side * 18.0f;
        mPositionBuffer[mCurrentBlurBuffer][1] = position + forward * 70.0f + side * 18.0f;
        mPositionBuffer[mCurrentBlurBuffer][2] = position - forward * 70.0f + side * 18.0f;
        mPositionBuffer[mCurrentBlurBuffer][3] = position - forward * 70.0f - side * 18.0f;
    } else {
        mNumActiveBlurBuffers = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/trickboostfx", func_002EB198__13cTrickBoostFX);

