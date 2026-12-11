#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AF010", __Q24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
RCMP::AV_SUBTITLE_ARRAY::AV_SUBTITLE_ARRAY()
{
    mSubTitle = 0;
    mNumberOfSubtitle = 0;
}
#endif
