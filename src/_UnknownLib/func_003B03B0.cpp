#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B03B0", SetPosY__Q24RCMP11AV_SUBTITLEi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetPosY(int PosY)
{
    mPosY = PosY;
}
#endif
