#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AE2F8", SetSubtitle__Q24RCMP11PspAvPlayerPQ24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
void RCMP::PspAvPlayer::SetSubtitle(AV_SUBTITLE_ARRAY* SubtitleArray)
{
    mSubtitleArray = SubtitleArray;
}
#endif
