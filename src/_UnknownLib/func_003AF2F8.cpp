#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AF2F8", GetNumberOfSubtitle__Q24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
unsigned int RCMP::AV_SUBTITLE_ARRAY::GetNumberOfSubtitle()
{
    return mNumberOfSubtitle;
}
#endif
