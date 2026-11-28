#include "common.h"
#include "fe/fecustom.h"

INCLUDE_ASM("_Unknown/cFECustom_getPlayerCtrlMask", getPlayerCtrlMask__C9cFECustomc);
#ifdef SKIP_ASM
unsigned char cFECustom::getPlayerCtrlMask(char userNum) const
{
    return mCtrlMask[userNum];
}
#endif
