#include "common.h"
#include "visualfx/snowfall.h"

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

INCLUDE_ASM("visualfx/snowfall", func_002E4F28);

INCLUDE_ASM("visualfx/snowfall", update__8cSnowBoxRC31tWorldPainterSnowfallParameters);

INCLUDE_ASM("visualfx/snowfall", updateForCameraPosition__8cSnowBoxRC8t4Vector);

INCLUDE_ASM("visualfx/snowfall", render__8cSnowBoxR8t4Matrixfff);

INCLUDE_ASM("visualfx/snowfall", __9cSnowFalli);

INCLUDE_ASM("visualfx/snowfall", _$_9cSnowFall);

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

