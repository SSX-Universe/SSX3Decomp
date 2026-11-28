#include "common.h"
#include "visualfx/snowfall.h"
#include "bx/memman.h"

#ifdef SKIP_ASM
// Wraps x back into [-range/2, range/2] by keeping its remainder modulo range.
inline void BringIntoRange(float& x, float range)
{
    if (x > range * 0.5f) {
        float q = x / range;
        q -= static_cast<float>(static_cast<int>(q));
        x = q * range - range;
    } else if (x < -(range * 0.5f)) {
        float q = x / range;
        q -= static_cast<float>(static_cast<int>(q));
        x = q * range + range;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", __8cSnowBoxi12eSnowBoxTypeffff);

INCLUDE_ASM("visualfx/snowfall", resetWind__8cSnowBox);
#ifdef SKIP_ASM
void cSnowBox::resetWind()
{
    mTotalTimeToWindChange = 0.0f;
    mResetWind = true;
    mCurrentTimeToWindChange = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/snowfall", _$_8cSnowBox);
#ifdef SKIP_ASM
cSnowBox::~cSnowBox()
{
}
#endif

INCLUDE_ASM("visualfx/snowfall", update__8cSnowBoxRC31tWorldPainterSnowfallParameters);

INCLUDE_ASM("visualfx/snowfall", updateForCameraPosition__8cSnowBoxRC8t4Vector);
#ifdef SKIP_ASM
void cSnowBox::updateForCameraPosition(const t4Vector& cameraPos)
{
    mOffset -= cameraPos;
    float x = mOffset.x;
    float y = mOffset.y;
    float z = mOffset.z;
    BringIntoRange(x, mBoxScale);
    BringIntoRange(y, mBoxScale);
    BringIntoRange(z, mBoxScale);
    mOffset = t4Vector(x, y, z, 1.0f);
}
#endif

INCLUDE_ASM("visualfx/snowfall", render__8cSnowBoxR8t4Matrixfff);

INCLUDE_ASM("visualfx/snowfall", __9cSnowFalli);

INCLUDE_ASM("visualfx/snowfall", _$_9cSnowFall);
#ifdef SKIP_ASM
cSnowFall::~cSnowFall()
{
    cMemMan::validate();
    for (int i = 0; i < 12; i++)
    {
        if (mSnowBoxes[i])
        {
            delete mSnowBoxes[i];
        }
    }
    cMemMan::validate();
}
#endif

INCLUDE_ASM("visualfx/snowfall", update__9cSnowFall);

INCLUDE_ASM("visualfx/snowfall", render__9cSnowFall);

INCLUDE_ASM("visualfx/snowfall", readFromReplayFrame__9cSnowFallP14cBxReplayFrame);
#ifdef SKIP_ASM
// Despite the name this reads nothing from the frame: it only restarts the wind of every snow box.
void cSnowFall::readFromReplayFrame(cBxReplayFrame*)
{
    for (int i = 0; i < 12; i++) {
        if (mSnowBoxes[i] != 0) {
            mSnowBoxes[i]->resetWind();
        }
    }
}
#endif

