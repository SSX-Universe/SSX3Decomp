#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AF258", FindSubtitle__Q24RCMP17AV_SUBTITLE_ARRAYUi);
#ifdef SKIP_ASM
// Binary search: the last subtitle whose frame number is below Frame (the first when none is), 0 when there are
// none.
RCMP::AV_SUBTITLE* RCMP::AV_SUBTITLE_ARRAY::FindSubtitle(unsigned int Frame)
{
    if (mNumberOfSubtitle == 0) {
        return 0;
    }
    int hi = mNumberOfSubtitle;
    AV_SUBTITLE* subtitles = mSubTitle;
    int lo = -1;
    while (hi - lo >= 2) {
        int mid = (hi + lo) / 2;
        if (Frame <= subtitles[mid].mFrameNumber) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    int i = hi - 1;
    if (i < 0) {
        i = 0;
    }
    i = (i < (int)mNumberOfSubtitle - 1) ? i : mNumberOfSubtitle - 1;
    return &subtitles[i];
}
#endif
