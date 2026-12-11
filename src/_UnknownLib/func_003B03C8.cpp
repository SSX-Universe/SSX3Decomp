#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B03C8", SetStrID__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetStrID(unsigned int StrID)
{
    mStrID = StrID;
}
#endif
