#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B03D0", SetFrameNumber__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetFrameNumber(unsigned int FrameNumber)
{
    mFrameNumber = FrameNumber;
}
#endif
