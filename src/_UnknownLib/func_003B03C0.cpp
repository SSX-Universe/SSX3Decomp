#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B03C0", SetHeight__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetHeight(unsigned int Height)
{
    mHeight = Height;
}
#endif
