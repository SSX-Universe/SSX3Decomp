#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AE718", GetSubtitle__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
// The subtitle for the decoded frame, or for the goal frame before the first decode (PSP name).
RCMP::AV_SUBTITLE* RCMP::PspAvPlayer::GetSubtitle()
{
    if (mSubtitleArray != 0) {
        if (mFrame != 0) {
            return mSubtitleArray->FindSubtitle(mCurrentFrame);
        } else {
            return mSubtitleArray->FindSubtitle((unsigned int)mGoalFrame);
        }
    }
    return 0;
}
#endif
