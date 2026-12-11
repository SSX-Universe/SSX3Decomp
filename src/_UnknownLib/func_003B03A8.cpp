#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B03A8", SetPosX__Q24RCMP11AV_SUBTITLEi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetPosX(int PosX)
{
    mPosX = PosX;
}
#endif
