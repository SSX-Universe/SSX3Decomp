#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AF230", GetSubtitle__Q24RCMP17AV_SUBTITLE_ARRAYUi);
#ifdef SKIP_ASM
// The subtitle at that index; 0 past the end (the index equal to the count still passes).
RCMP::AV_SUBTITLE* RCMP::AV_SUBTITLE_ARRAY::GetSubtitle(unsigned int Subtitle)
{
    if (mNumberOfSubtitle < Subtitle) {
        return 0;
    }
    return &mSubTitle[Subtitle];
}
#endif
