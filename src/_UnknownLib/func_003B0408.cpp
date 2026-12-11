#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003B0408", SetB__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetB(unsigned int b)
{
    mB = b;
}
#endif
